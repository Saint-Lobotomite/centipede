#ifndef SCORPION_HH
#define SCORPION_HH

#include "body.hh"

struct Scorpion_t {
  bool active = false;

  bool dying = false;

  uint32_t lifetime = 0;

  uint8_t speed = 1;
  char hdir = 1;

  Body_t body = {};
};
 
extern Scorpion_t kScorpion_registry;

bool ScorpionCanSpawn();

void Construct(Scorpion_t **self);
void Destruct(Scorpion_t *self);

void Dead(Scorpion_t *self);

void Tick(Scorpion_t *self);

#endif // SCORPION_HH