#include "mushroom.hh"

#include <stdio.h>
#include <stdlib.h>

#include "../loader.hh"
#include "../score.hh"

// Hileras de abajo que cuentan para la flea
const uint8_t kLower_rows = 12;

// Hileras de abajo
uint8_t g_lower_mushroom_c = 0;

Mushroom_t kMushroom_registry[30][32] = {{}};

bool IsValidMushroom(uint8_t x, uint8_t y) {
  return (
    x >= 0 && y >= 0
    && x < kTileSize.x
    && y < kTileSize.y
  );
}

Mushroom_t* GetMushroom(int x, int y) {
  x /= 8; y /= 8;
  return (
    IsValidMushroom(x, y)
    && kMushroom_registry[x][y].active
  ) ? &kMushroom_registry[x][y] : nullptr;
}

Mushroom_t* GetMushroom(Vector2_t pos) {
  return GetMushroom(pos.x, pos.y);
}


void Construct(Mushroom_t **self, uint8_t x, uint8_t y) {
  if (
    IsValidMushroom(x, y)
    && !kMushroom_registry[x][y].active
  ) {
    (*self) = &kMushroom_registry[x][y];

    (**self) = {};

    (*self)->active = true;
    (*self)->body.position = {x*8, y*8};
    
    UpdateTrack(*self);

    if (y >= kTileSize.y - kLower_rows)
      g_lower_mushroom_c++;
  } else {
    (*self) = nullptr;
  }
}

void Destruct(Mushroom_t *self) {
  if (self->active) {
    // El texto de la pantalla tambien son setas (health 5) pero no se cuentan
    if (
      self->health <= 4
      && self->body.position.y / 8 >= kTileSize.y - kLower_rows
      && g_lower_mushroom_c > 0
    )
        g_lower_mushroom_c--;
  
    self->active = false;
  }
}


void UpdateTrack(Mushroom_t *self) {
  self->body.track = g_assets.mushroom[self->poisoned ? 1 : 0];
  self->body.track_tick = 4 - self->health;
}


void Damage(Mushroom_t *self) {
  if (self->health < 5) {
    self->health--;

    if (self->health == 0) {
      Destruct(self);
      Score(1);
    } else {
      self->body.track_tick = 4 - self->health;
    }
  } 
}

void Poison(Mushroom_t *self) {
  if (self->health < 5) {
    self->poisoned = true;
    UpdateTrack(self);
  }
}


void ClearMushrooms() {
	for (int j = 1; j < kTileSize.y; j++) {
    for (int i = 0; i < kTileSize.x; i++) {
			Destruct(&kMushroom_registry[i][j]);
    }
  } 
}

void SpreadMushrooms() {
	uint8_t col, row = 1;
	Mushroom_t *mush;

	for (uint8_t c = 0; c < 46; c++) {
		col = rand() % kTileSize.x;

		Construct(&mush, col, row);

		row++;
		if (row >= kTileSize.y -1) row = 1; // Ultima hilera es el espacio jugable del jugador
	}
}