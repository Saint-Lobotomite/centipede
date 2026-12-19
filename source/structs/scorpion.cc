#include "scorpion.hh"

#include "../score.hh"
#include "../game.hh"

#include "centipede.hh"
#include "flea.hh"
#include "mushroom.hh"

Scorpion_t kScorpion_registry = {};

bool ScorpionCanSpawn() {
  return (
    !kFlea_registry.active && !kScorpion_registry.active

    && CentipedeLength(g_game.current_player->rounds) < 11
    && g_game.tick % 256 == 0
    && rand() % 4 == 0
  );
}

void Construct(Scorpion_t **self) {
  Destruct(&kScorpion_registry);

  (*self) = &kScorpion_registry;
  (**self) = {};

  (*self)->active = true;

  (*self)->body.track = g_assets.scorpion;
  

  if (g_game.current_player->score < 20000) 
    (*self)->speed = 1;
  else 
    (*self)->speed = rand() % 4 == 0 ? 1 : 2; // 1/4 veces es lento


  char roll = rand() % 2; // 0 Izquierda, 1 Derecha

  (*self)->hdir = -char( // -1 Derecha, 1 Izquierda
    (float(roll) - .5)*2
  );

  (*self)->body.position = {
    -8 + (kWindowSize.x + 8) *roll,
    ( 2 + (rand() % 16) ) * 8 // Hileras 2 a 17 (0 siendo top)
  };

  g_audio.play(g_assets.sound_scorpion);
}


void Destruct(Scorpion_t *self) {
  self->active = false;

  // Por si acaso
  g_audio.stopAudioSource(g_assets.sound_scorpion);
}

void Dead(Scorpion_t *self) {
  self->dying = true;
  self->body.track = g_assets.explosion;
	self->body.track_tick = 0;

  Score(1000);

  g_audio.stopAudioSource(g_assets.sound_scorpion);
  g_audio.play(g_assets.sound_explosion);
}

void Tick(Scorpion_t *self) {
  if (self->dying) { 
    if (self->body.track_tick == 5) 
      Destruct(self);
    
    else if (g_game.tick % 2) Tick(&self->body);
  } else {

    Move(&self->body, {self->speed * self->hdir, 0});

    Mushroom_t *mush = GetMushroom(self->body.position);
    if (mush) Poison(mush);

    if (self->body.position.x < -8 || self->body.position.x > kWindowSize.x)
      Destruct(self); // Seppuku
    else if (g_game.tick % 4 == 0) 
      Tick(&self->body);
  }
}