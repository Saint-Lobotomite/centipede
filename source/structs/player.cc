#include "player.hh"

#include <math.h>
#include <stdio.h>

#include <esat/input.h>
#include <esat/input.h>

#include "../game.hh"
#include "../loader.hh"

#include "../collision-handler.hh"
#include "mushroom.hh"
#include "centipede.hh"
#include "scorpion.hh"


Player_t kPlayer_registry[3] = {};

void Dead(Player_t *self) {
	self->dying = true;

	self->body.position.x -= 4;

	self->body.track_tick = 0;
	self->body.track = g_assets.player_explosion;

	g_audio.play(g_assets.sound_death);

	Destruct(&kScorpion_registry); // Si, el scorpion desaparece al morir el jugador
}

void UpdateTrack(Player_t *self) {
	if (!self->dying)
  	self->body.track_tick = self->shot_active;
}


void Tick(Player_t *self) {
	// Muerte gestionada en PlayerDead_Subroutine
	
	// Update Shot
	if (self->shot_active) {
		Move(&self->shot, {0, -8});
	
		if (BoundaryClamp(&self->shot)) {

			self->shot_active = false;
			UpdateTrack(self);

		} else {
			// Check colisiones

			Mushroom_t *mush = GetMushroom(self->shot.position);

			if (mush) {
				Damage(mush);
				self->shot_active = false;
				UpdateTrack(self);
			}
			
		}
	}

	// Update Player
	// Delta calculado por update.cc
	Vector2_t start_pos = self->body.position;
	Vector2_t old_pos;

	double magnitude;

	double delta[2];
	
  for (int i = kPlayer_speed; i > 0; i--) {
		old_pos = self->body.position;

		// Lo que nos queda por recorrer
		delta[0] = double(g_game.player_delta.x - (old_pos.x - start_pos.x));
		delta[1] = double(g_game.player_delta.y - (old_pos.y - start_pos.y));

    if (delta[0] == 0 && delta[1] == 0) { i = 0; }
    else {

			// Delta unitario
      magnitude = sqrt(
				delta[0] * delta[0]
				+ delta[1] * delta[1]
			);
			delta[0] /= magnitude;
			delta[1] /= magnitude;

			self->body.position.x += (int)round(delta[0]);
			if (IsMushroomBlocked(self)) 
				self->body.position.x = old_pos.x;

			self->body.position.y += (int)round(delta[1]);
			if (IsMushroomBlocked(self)) 
				self->body.position.y = old_pos.y;

			self->body.position.x = clamp(self->body.position.x, 0, kWindowSize.x - 8);
			self->body.position.y = clamp(self->body.position.y + 2, 
				g_game.state == kGameState_Menu ? kAttractBounds.x : kPlayableBounds.x, 
				g_game.state == kGameState_Menu ? kAttractBounds.y : kPlayableBounds.y
			) - 2;
    }
	}

}

void Reset(Player_t *self) {
	self->shot_active = false;
	UpdateTrack(self);

	MoveTo(&self->body, {
		kWindowSize.x / 2,
		kWindowSize.y - 16
	});

	self->active = true;
}

void Shoot(Player_t *self) {
	if (!self->shot_active) {
		
		self->shot.position = Sum(
			self->body.position,
			{ 3, 0 }
		);

		Mushroom_t *mush = IsMushroomBlocked(self); // Miramos si el jugador esta directamente tocando una seta o si esta dentro de una (para evitar softlock ya que no te podrias mover)
		if (!mush) mush = GetMushroom(self->shot.position);

		if (mush) {
			Damage(mush);
		} else {

			self->shot_active = true;
			UpdateTrack(self);
		}

		g_audio.stopAudioSource(g_assets.sound_shot);
		g_audio.play(g_assets.sound_shot);
	}
}


void GenerateField(Player_t *self) {
	uint8_t *word;
	uint8_t selector;
	uint32_t index;

	uint8_t col, row = 0;

	for (uint8_t c = 0; c < 46; c++) {
		col = rand() % kTileSize.x; // Elejimos COLUMNA aleatoria por cada hilera

		index = row * 30 + col;

		word = &self->field[index/8];

		selector = 1 << (index%8);

		(*word) |= selector;

		row++;
		if (row >= 30) row = 0; // Ultima hilera es el espacio jugable del jugador
	}
}


void SaveField(Player_t *self) {
	uint8_t j, i; // Centinelas
	
	uint8_t *word;
	uint8_t selector;
	uint32_t index;

	// memset: ya me olvidaron estos cabrones
	for (j = 0; j < kTileSize.y - 2; j++) {
		for (i = 0; i < kTileSize.x; i++) {
			index = j * 30 + i;
			self->field[index/8] = 0;
		}
	}

	// j = 0 son los score
	// j = kTileSize-1 es espacio reservado del jugador y el copyright 
	for (j = 1; j < kTileSize.y - 1; j++) {
		for (i = 0; i < kTileSize.x; i++) {

			if (
				kMushroom_registry[i][j].active 
				&& kMushroom_registry[i][j].health <= 4
			) { // Necesariamente existe
				index = (j-1) * 30 + i;

				word = &self->field[index/8];

				selector = 1 << (index%8);

				(*word) |= selector;
			}

		}
	}
}

void LoadField(Player_t *self) {
	ClearMushrooms();

	uint8_t j, i; // Centinelas
	
	uint8_t *word;
	uint8_t selector;
	uint32_t index;

	Mushroom_t *dummy;
 
	for (j = 0; j < kTileSize.y - 2; j++) {
		for (i = 0; i < kTileSize.x; i++) {
			index = j * 30 + i;

			word = &self->field[index/8];
			
			selector = 1 << (index%8);

			if ((*word) & selector)
				Construct(&dummy, i, j+1);
		}
	}
}