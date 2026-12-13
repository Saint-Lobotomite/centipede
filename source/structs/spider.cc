#include <stdio.h>
#include <stdlib.h>

#include "spider.hh"

#include "../game.hh"
#include "../loader.hh"

Spider_t kSpider_registry = {};

void Construct(Spider_t **self) {
  (*self) = &kSpider_registry;
  (**self) = {};

  (*self)->active = true;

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
}

void Tick(Spider_t *self) {
  self->lifetime++;

  if (!self->lifetime <= 96) { // the patient
    self->next_decision--;

    if (self->next_decision <= 0) {
      self->next_decision = 48;

      if (rand() % 2) self->vdir *= -1;

      // Si la araña esta parada horizontalmente, hacemos que se mueva en su direccion original. Si no, la paramos
      if (rand() % 2)
        self->hdir = self->hdir?
          0 : self->hdir = self->o_hdir;
    }

    // A partir de 80k puntos, el limite superior de la araña va bajando 8 pixeles por cada 20k puntos, con un limite de 160k puntos
    uint8_t top = 152;
    if (g_game.current_player->score > 80000)
      top -= (clamp(g_game.current_player->score - 60000, 100000) / 20000) * 8;

    if (self->body.position.y <= top) vdir = 1;

    Move(&self->body, Mult(
      {self->hdir, self->vdir},
      self->speed
    ));

    Mushroom_t *mush = GetMushroom(self->body.position);
    if (mush && mush->health <= 4)
      Destruct(mush);
  }


  Tick(&self->body);
}