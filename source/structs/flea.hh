#ifndef FLEA_HH
#define FLEA_HH

#include "body.hh"

struct Flea_t {
  bool active = false;

  bool dying = false;

  uint32_t lifetime = 0;

  uint8_t speed = 1;

  Body_t body = {};
};
 
extern Flea_t kFlea_registry;

bool FleaCanSpawn();

void Construct(Flea_t **self);
void Destruct(Flea_t *self);

void Dead(Flea_t *self);

void Tick(Flea_t *self);

#endif // FLEA_HH