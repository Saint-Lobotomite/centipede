#include <stdio.h>

#include "centipede.hh"

#include "../loader.hh"
#include "../score.hh"
#include "../collision-handler.hh"
#include "mushroom.hh"


Centipede_t kCentipede_registry[kCentipede_registry_capacity] = {};

int g_centipede_spawner_tick = -1; // Locked
uint8_t g_centipede_spawner_c = 0;

void Construct(Centipede_t **self) {
  for (uint8_t i = 0; i < kCentipede_registry_capacity; i++) {
    if (!kCentipede_registry[i].active) {
			(*self) = &kCentipede_registry[i];
			
			(**self) = {};

     	(*self)->active = true;
			UpdateTrack(*self);

      i = kCentipede_registry_capacity;
    }
  }
}


void Destruct(Centipede_t *self) {
  self->active = false;
}

void Dead(Centipede_t *self) {
	self->dying = true;

	if (self->heading) {
		Score(10);

		self->heading->tailing = nullptr;
	} else {
		Score(100);
	}
	
	self->heading = nullptr;

	if (self->tailing) {
		self->tailing->heading = nullptr;
	}

	self->tailing = nullptr;

	self->body.track = g_assets.explosion;
	self->body.track_tick = 0;

	g_audio.play(g_assets.sound_explosion);

	Mushroom_t *mush;
	Vector2_t pos = Sum(self->body.position, { self->hdir*5 + 4, 0 });
	Construct(&mush, pos.x /8, pos.y /8);
}

void UpdateSpeed(Centipede_t *self) {
	bool last_one = true;

	for (uint8_t i = 0; i < kCentipede_registry_capacity && last_one; i++) {
		if (&kCentipede_registry[i] != self && kCentipede_registry[i].active == true) {
			last_one = false;
		}
	}

	if (last_one) {
		self->speed = 4;
	}
}

void UpdateTrack(Centipede_t *self) {
	uint8_t offset = self->heading == nullptr ? 0 : 8;
	uint8_t mod = abs(self->body.position.y) % 8;
	
	uint8_t track = self->hdir < 0 ? kCentipedeTrack_Left : kCentipedeTrack_Right;

	if (mod > 0) { // No es multiplo de 8: traversando una casilla
		if (2 < mod && mod < 6 ) { // 3 - 5
			track = self->vdir > 0 ? kCentipedeTrack_Down : kCentipedeTrack_Up;
		} else {
			// Añadir 1 convierte Left->DownLeft
			// Añadir 2 convierte Left->UpLeft
			// Igual para Right
			track += self->vdir > 0 ? 1 : 2; 
		}
	}
	
  self->body.track = g_assets.centipede[track + offset];
}

void LinkTo(Centipede_t *self, Centipede_t *other) {
  self->heading = other;
  other->tailing = self;
	
	self->speed = other->speed;

  UpdateTrack(self);
}


void Tick(Centipede_t *self) {
	if (self->dying) { if (self->body.track_tick == 5) Destruct(self); }
	else {

		bool turning = self->body.position.y % 8 != 0;

		if (!turning) {

			if (self->heading) {
				// Si la diferencia de altura entre él y el que sigue es de una casilla o mayor
				turning = abs(self->heading->body.position.y - self->body.position.y) >= 8;
			} else {
				if (g_audio.countAudioSource(g_assets.sound_feet) == 0) 
					g_audio.play(g_assets.sound_feet);

				turning = self->body.position.y == 0 // Para que empieze a bajar en cuanto aparece
				|| self->poisoned 
				|| IsEdgeAhead(self) 
				|| IsMushroomAhead(self)
				|| IsCreatureAhead(self);
			}

			if (turning) { // Elegimos la direccion vertical
				if (
					self->vdir > 0 
					&& self->body.position.y >= kPlayableBounds.y // Fondo
				) {
					self->vdir = -1;
					self->poisoned = false;
				} else if (
					self->vdir < 0
					&& self->body.position.y <= kPlayableBounds.x // Maximo del jugador
				) {
					self->vdir = 1;
				}
			}
		}

		if (turning) {
			self->body.position.y += self->speed * self->vdir;
			UpdateTrack(self);
		}
			
		if(self->body.position.y > 0)
			self->body.position.x += self->speed * self->hdir;

		if (self->body.position.y % 8 == 4) {
			self->hdir = -self->hdir;
			UpdateTrack(self);

			UpdateSpeed(self); // Miramos si es la ultima

			if (self->body.position.y == (kPlayableBounds.y -4)) { // Centipede toca fondo
				if (g_centipede_spawner_tick == -1) g_centipede_spawner_tick = 192;
			}
		}

	}

	Tick(&self->body);
	if (self->heading) Tick(self->heading);
}


// Ahead

bool IsEdgeAhead(Centipede_t *self) {
	return BoundaryCheck(
		Sum(
			self->body.position,
			{ self->hdir*5, 0 }
		)
	);
}

bool IsMushroomAhead(Centipede_t *self) {
	Vector2_t pos = self->body.position;
	pos.x += (self->hdir < 0) ? -5 : 12;

	Mushroom_t *mush = GetMushroom(pos);

	if (mush) {

		if (mush->poisoned) self->poisoned = true;
		return true;

	} else {

		mush = GetMushroom(self->body.position);
		
		if (mush) {
			if (mush->poisoned) self->poisoned = true;
			return true;
		} else
			return false;
			
	}
}

bool IsCreatureAhead(Centipede_t *self) {
	bool ret = false;

	Centipede_t *other;

	int dist;
	uint8_t lo;
	
	// Solo se utilizan los cuerpos en comparacion asi que para expandir loopea a traves de todos los cuerpos para reutilizar el cuerpo del loop

	for (uint8_t i = 0; i < kCentipede_registry_capacity && !ret; i++) {
		other = &kCentipede_registry[i];

		if (
			other != self 
			&& other->active
			&& !other->dying
			&& other->body.position.y == self->body.position.y
		) {

			// Distancia, si esta delante es positivo, si esta detras es negativo
			dist = (other->body.position.x - self->body.position.x) * self->hdir;

			// Moviendose hacia la izquierda (hdir < 0) es 1-12 px
			// Moviendose hacia la derecha 	 (hdir > 0) es 1-11 px
			lo = (self->hdir < 0)? 1 : 0;
			ret = (dist >= lo && dist <= lo + 11);
		}
	}

	return ret;
}



void ClearCentipedes() {
	for (uint8_t i = 0; i < kCentipede_registry_capacity; i++) {
		Destruct( &kCentipede_registry[i] );
	}
}

// Longitud del ciempies principal en una ronda (ciclo de 24 rondas)
uint8_t CentipedeLength(uint8_t rounds) {
	uint8_t r = rounds % 24;

	return (r == 23) ? 12 : 12 - (r + 1) / 2;
}

void SpreadCentipedes(uint8_t rounds) {
	ClearCentipedes();

	uint8_t r = rounds % 24;

	uint8_t length = CentipedeLength(rounds);
	uint8_t heads = kCentipede_registry_capacity - length; // Cabezas sueltas

	bool fast = (r % 2 == 0) || g_game.current_player->score >= 40000;
	uint8_t body_speed = fast ? 4 : 2;

	Centipede_t *centi;
	Centipede_t *past = nullptr;

	uint8_t i;
	char roll = rand() % 2;

	for (i = 0; 
		i < kCentipede_registry_capacity - heads; 
		i++
	) {
		centi = &kCentipede_registry[i];
		Construct(&centi);

		centi->speed = body_speed;

		centi->body.position = {
			(15 - roll) * 8,
			0
		};

		centi->hdir = roll == 0? -1 : 1;

		centi->body.track_tick = i;
		
		UpdateTrack(centi);

		if (past != nullptr) 
			LinkTo(centi, past);
		
		past = centi;
	}


	for (i = 0; i < heads; i++) {
		centi = &kCentipede_registry[i];
		Construct(&centi);

		centi->hdir = rand() % 2 == 0? -1 : 1;

		centi->body.position = {
			(1 + rand() % (kTileSize.x-2)) * 8,
			0
		};

		centi->speed = 4;

		UpdateTrack(centi);
	}
}