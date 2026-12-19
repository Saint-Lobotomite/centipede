#ifndef COLLISION_HANDLER_HH
#define COLLISION_HANDLER_HH

#include "cirno.hh"
#include "structs/body.hh"

#include "structs/player.hh"
#include "structs/centipede.hh"
#include "structs/spider.hh"
#include "structs/flea.hh"
#include "structs/scorpion.hh"
#include "structs/mushroom.hh"


bool BoundaryCheck(Vector2_t pos, Vector2_t size = { 8, 8 });
bool BoundaryClamp(Body_t *self);

bool BoundaryClamp(Vector2_t *pos, Vector2_t size = { 8, 8 });

Vector2_t AABBOverlap(Body_t *A, Body_t *B);
bool IsOverlapping(Body_t *A, Body_t *B);
bool IsOverlapping(
  Vector2_t pA, Vector2_t sA,
  Vector2_t pB, Vector2_t sB
);

Mushroom_t* IsMushroomBlocked(Player_t *A);

bool ShotCollide(Player_t *A, Centipede_t *B);
bool ShotCollide(Player_t *A, Spider_t *B);
bool ShotCollide(Player_t *A, Flea_t *B);
bool ShotCollide(Player_t *A, Scorpion_t *B);

bool Collide(Player_t *A, Centipede_t *B);
bool Collide(Player_t *A, Spider_t *B);
bool Collide(Player_t *A, Flea_t *B);
bool Collide(Player_t *A, Scorpion_t *B);

#endif // COLLISION_HANDLER_HH