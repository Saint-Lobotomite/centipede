#include <stdio.h>
#include <stdlib.h>

#include "spider.hh"

#include "../game.hh"
#include "../loader.hh"
#include "../score.hh"
#include "centipede.hh"
#include "mushroom.hh"

// Lo que tarda en reaparecer desde que le disparan (recreativa: 128 frames)
const int kSpider_dying_ticks = 128;

// Lo que dura la explosion: 6 frames de animacion, 2 ticks cada uno
const int kSpider_explosion_ticks = 12;


Spider_t kSpider_registry = {};

void Construct(Spider_t **self) {
  Destruct(&kSpider_registry);
  
  (*self) = &kSpider_registry;
  (**self) = {};
  
  (*self)->active = true;
  
  (*self)->speed = (g_game.current_player->score >= 1000) ? 2 : 1;
  
  (*self)->body.track = g_assets.spider;
  
  
  char roll = rand() % 2; // 0 Izquierda, 1 Derecha
  
  (*self)->hdir = -char( // -1 Derecha, 1 Izquierda
    (float(roll) - .5)*2
  );
  
  (*self)->o_hdir = (*self)->hdir;
  
  (*self)->body.position = {
    -16 + (kWindowSize.x + 16) *roll,
    152
  };
  
  (*self)->next_decision = 15 + (rand()% 32); // Entre 15 y 47
}

void Destruct(Spider_t *self) {
  self->active = false;

  // Por si acaso
  g_audio.stopAudioSource(g_assets.sound_spider);
}



// Cada vez  decide si invierte la direccion vertical y si para o
static void Decide(Spider_t *self) {
  self->next_decision--;
  if (self->next_decision > 0) return;

  self->next_decision = 48;

  if (rand() % 2) self->vdir *= -1;

  // Si la araña esta parada horizontalmente, hacemos que se mueva en su direccion original. Si no, la paramos
  if (rand() % 2)
    self->hdir = self->hdir? 0 : self->o_hdir;
}



// Rutina de movimiento e interacciones (comer y rebotar)
static void Walk(Spider_t *self) {
  // A partir de 80k puntos, el limite superior va bajando 8 pixeles por cada 20k puntos, con un limite de 160k puntos
  uint8_t top = 152;
  if (g_game.current_player->score > 80000)
    top += (min(g_game.current_player->score - 60000, 100000) / 20000) * 8;

  if (self->body.position.y <= top) self->vdir = 1;
  else if (self->body.position.y >= kPlayableBounds.y) self->vdir = -1; // Fondo

  Move(&self->body, Mult(
    {self->hdir, self->vdir},
    self->speed
  ));

  Mushroom_t *mush = GetMushroom(Sum(self->body.position, {4,0}));
  if (mush && mush->health <= 4)
    Destruct(mush);

  if (IsCreatureAhead(self)) self->vdir = -self->vdir;
}



// Cambia la explosion por el texto de puntos. Se queda quieto y dentro de la pantalla
static void ShowScoreText(Spider_t *self) {
  self->body.track = g_assets.score;
  self->body.track_tick = self->score_frame;

  self->body.position.x = clamp(
    self->body.position.x - 4, // Deshacemos el +4 de la explosion
    0, kWindowSize.x - 16
  );
}




void Tick(Spider_t *self) {
  self->lifetime++;

  bool animate = false;

  if (self->dying) {
    self->next_decision--;

    // La explosion avanza un frame cada 2 ticks. Despues el texto no se anima
    animate = (
      self->next_decision > kSpider_dying_ticks - kSpider_explosion_ticks
      && self->next_decision % 2 == 0
    );

    if (self->next_decision == kSpider_dying_ticks - kSpider_explosion_ticks)
      ShowScoreText(self);

    if (self->next_decision <= 0)
      Construct(&self); // Respawn

  } else if (self->lifetime > 96) { // ~1.6s antes de empezar a moverse
    if (self->lifetime == 97) g_audio.play(g_assets.sound_spider);

    Decide(self);
    Walk(self);

    animate = (self->lifetime % 4 == 0); // Las patas cambian cada 4 ticks

    // Ha cruzado la pantalla y salido por el otro lado
    if (self->body.position.x < -16 || self->body.position.x > kWindowSize.x) {
      Construct(&self); // Respawn
      animate = false;
    }
  }

  if (animate) Tick(&self->body);
}



void Dead(Spider_t *self) {
  // Puntos segun la distancia vertical con el jugador
  // menos de 22 px = 900, menos de 64 px = 600, el resto 300
  int dist = abs(self->body.position.y - g_game.current_player->body.position.y);

  self->score_frame = dist < 22 ? 2 : (dist < 64 ? 1 : 0); // Frames: 0 = 300, 1 = 600, 2 = 900
  Score(300 * (self->score_frame + 1));

  self->dying = true;
  self->next_decision = kSpider_dying_ticks;

  self->body.track = g_assets.explosion;
  self->body.track_tick = 0;
  self->body.position.x += 4;

  g_audio.stopAudioSource(g_assets.sound_spider);
  g_audio.play(g_assets.sound_explosion);
}




/*
Moviendose a la derecha: segmento a 1-12 px a su izquierda
Moviendose a la izquierda: segmento a 0-11 px a su derecha
Parada: igual que a la derecha (1-12 px a su izquierda)

Los centipedes NO comprueban a la araña, solo la araña a ellos.
*/

bool IsCreatureAhead(Spider_t *self) {
  bool ret = false;

  Centipede_t *other;

  // Se comparan los centros (sprite de la araña 16 px, del centi 8 px)
  int spider_center = self->body.position.x + 8;
  int dist;

  for (uint8_t i = 0; i < kCentipede_registry_capacity && !ret; i++) {
    other = &kCentipede_registry[i];

    if (
      other->active
      && !other->dying
      && other->body.position.y == self->body.position.y
    ) {
      int other_center = other->body.position.x + 4;

      if (self->hdir < 0) { // Izquierda: ventana a su derecha
        dist = other_center - spider_center;
        ret = (dist >= 0 && dist <= 11);
      } else { // Derecha o parada: ventana a su izquierda
        dist = spider_center - other_center;
        ret = (dist >= 1 && dist <= 12);
      }
    }
  }

  return ret;
}
