#ifndef MUSHROOM_HH
#define MUSHROOM_HH

#include "../cirno.hh"
#include "body.hh"
#include "../game.hh"

struct Mushroom_t {
  bool active = false;

  bool poisoned = false;
  uint8_t health = 4;

  Body_t body = {};
};

//const Vector2_t kMushroom_registry_size = {32, 30}; 

extern uint8_t g_lower_mushroom_c; // Flea
extern Mushroom_t kMushroom_registry[30][32];

bool IsValidMushroom(uint8_t x, uint8_t y);
Mushroom_t* GetMushroom(int x, int y);
Mushroom_t* GetMushroom(Vector2_t pos);

void Construct(Mushroom_t **self, uint8_t x, uint8_t y);
void Destruct(Mushroom_t *self);

void UpdateTrack(Mushroom_t *self);

void Damage(Mushroom_t *self);

void Poison(Mushroom_t *self);

void ClearMushrooms();
void SpreadMushrooms();

#endif // MUSHROOM_HH