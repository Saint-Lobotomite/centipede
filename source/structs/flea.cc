#include "flea.hh"

#include <stdlib.h>

#include "scorpion.hh"
#include "mushroom.hh"
#include "centipede.hh"
#include "../game.hh"
#include "../loader.hh"
#include "../score.hh"

Flea_t kFlea_registry = {};

bool FleaCanSpawn() {
  Player_t *player = g_game.current_player;

  if (
    !kFlea_registry.active && !kScorpion_registry.active // Comparte hueco con el escorpion
    && CentipedeLength(player->rounds) < 12
  ) {

    // El score solo mira los digitos de diez mil y cien mil (1.234.567 -> 23)
    uint32_t tenk = (player->score / 10000) % 100;

    // Binary Coded Decimal (23 -> 0x23)
    uint8_t score_bcd = (tenk / 10) * 16 + (tenk % 10);

    uint8_t max_mushrooms = (score_bcd < 0x02) ? 5 : 9; // 20k

    if (score_bcd >= 0x12) // 120K: sube 1 cada 20K
      max_mushrooms = (score_bcd >> 1) + 6;

    return g_lower_mushroom_c <= max_mushrooms;
  } else 
    return false;
}

void Construct(Flea_t **self) {
  Destruct(&kFlea_registry);

  (*self) = &kFlea_registry;
  (**self) = {};

  (*self)->active = true;

  (*self)->body.track = g_assets.flea;
  
  (*self)->speed = g_game.current_player->score < 60000 ? 2 : 3;

  (*self)->body.position = {
    (rand() % kTileSize.x) * 8,
    0 
  };

  g_audio.play(g_assets.sound_flea);
}

void Destruct(Flea_t *self) {
  self->active = false;

  // Por si acaso
  g_audio.stopAudioSource(g_assets.sound_flea);
}

void Dead(Flea_t *self) {
  self->dying = true;
  self->body.track = g_assets.explosion;
	self->body.track_tick = 0;

  g_audio.stopAudioSource(g_assets.sound_flea);
  g_audio.play(g_assets.sound_explosion);

  Score(200);
}

void Tick(Flea_t *self) {
  if (self->dying) { 
    if (self->body.track_tick == 5) 
      Destruct(self);
    
    else if (g_game.tick % 2) Tick(&self->body);
  }
	else {
    
    Move(&self->body, {0, self->speed});

    // Check cada 4 ticks, 1/4%
    if (g_game.tick % 4 == 0 && rand() % 4 == 0) {
      
      Vector2_t pos = Div(Sub(self->body.position, {0, 4}), 8);
      
      // No en la hilera del marcador ni en la del jugador (bottom)
      if (pos.y >= 1 && pos.y < kTileSize.y - 1) {
        Mushroom_t *mush; Construct(&mush, pos.x, pos.y); // No hace nada si ya hay una
      }
    }

    if (self->body.position.y > kPlayableBounds.y - 4) // Sale por abajo
      Destruct(self);
    else
      if (g_game.tick % 4 == 0) Tick(&self->body); // Tick de anim cada 4f
  }
}
