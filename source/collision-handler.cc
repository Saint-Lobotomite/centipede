#include "collision-handler.hh"

#include "game.hh"
#include "structs/mask.hh"

bool BoundaryCheck(Vector2_t pos, Vector2_t size) {
  return (
    pos.x + size.x > kWindowSize.x
  || pos.y + size.y > kWindowSize.y
  || pos.x < 0 || pos.y < 0
  );
}

bool BoundaryClamp(Body_t *self) {
  return BoundaryClamp(
    &self->position,
  	GetCurrentMask(self)->size
  );
}

bool BoundaryClamp(Vector2_t *pos, Vector2_t size) {
  Vector2_t old = (*pos);

  pos->x = clamp(pos->x, 0, kWindowSize.x - size.x);
  pos->y = clamp(pos->y, 0, kWindowSize.y - size.y);

  return (
      old.x != pos->x 
    || old.y != pos->y
  );
}

Vector2_t AABBOverlap(Body_t *A, Body_t *B) {
  // min(aMax, bMax) - max(aMin, bMin)
  
  Vector2_t sA = GetCurrentMask(A)->size;
  Vector2_t sB = GetCurrentMask(B)->size;

  return {
    min(A->position.x + sA.x, B->position.x + sB.x) 
    - max(A->position.x, B->position.x),

    min(A->position.y + sA.y, B->position.y + sB.y) 
    - max(A->position.y, B->position.y)
  };
}

bool IsOverlapping(
  Vector2_t pA, Vector2_t sA,
  Vector2_t pB, Vector2_t sB
) {
  return (
    min(pA.x + sA.x, pB.x + sB.x) 
    - max(pA.x, pB.x) > 0
    && min(pA.y + sA.y, pB.y + sB.y) 
    - max(pA.y, pB.y) > 0
  );
}

bool IsOverlapping(Body_t *A, Body_t *B) {
  Vector2_t sA = GetCurrentMask(A)->size;
  Vector2_t sB = GetCurrentMask(B)->size;

  return (
    min(A->position.x + sA.x, B->position.x + sB.x) 
    - max(A->position.x, B->position.x) > 0
    && min(A->position.y + sA.y, B->position.y + sB.y) 
    - max(A->position.y, B->position.y) > 0
  );
}

Mushroom_t* IsMushroomBlocked(Player_t *A) {
  // Devuelve la primera seta que toca alguna de las 4 esquinas, o nullptr

  Mushroom_t *mush = GetMushroom(A->body.position.x, A->body.position.y + 2);
  if (!mush) mush = GetMushroom(A->body.position.x + 7, A->body.position.y + 2);
  if (!mush) mush = GetMushroom(A->body.position.x,     A->body.position.y + 9);
  if (!mush) mush = GetMushroom(A->body.position.x + 7, A->body.position.y + 9);

  return mush;
}


bool ShotCollide(Player_t *A, Centipede_t *B) {
	if (IsOverlapping(&A->shot, &B->body)) {

		Dead(B);

		A->shot_active = false;
		UpdateTrack(A);

		return true;
	}
	return false;
}

bool ShotCollide(Player_t *A, Spider_t *B) {
	if (IsOverlapping(&A->shot, &B->body)) {

		Dead(B);

		A->shot_active = false;
		UpdateTrack(A);

		return true;
	}
	return false;
}

bool ShotCollide(Player_t *A, Flea_t *B) {
  if (IsOverlapping(&A->shot, &B->body)) {

    if (B->speed == 4) Dead(B);
    else B->speed = 4;

		A->shot_active = false;
		UpdateTrack(A);

		return true;
	}
	return false;
}

bool ShotCollide(Player_t *A, Scorpion_t *B) {
  if (IsOverlapping(&A->shot, &B->body)) {

		Dead(B);

		A->shot_active = false;
		UpdateTrack(A);

		return true;
	}
	return false;
}


bool Collide(Player_t *A, Centipede_t *B) {
	if (IsOverlapping(
    Sum(A->body.position, {0, 2}), // Evitamos que colisione la lengüita
    {8, 8},

    B->body.position,
    {8, 8}
  )) {

		Dead(A);
		Destruct(B);

		return true;
	}
	return false;
}

bool Collide(Player_t *A, Spider_t *B) {
	if (IsOverlapping(
    Sum(A->body.position, {0, 2}), // Evitamos que colisione la lengüita
    {8, 8},

    B->body.position,
    {16, 8}
  )) {

		Dead(A);
		Destruct(B);

		return true;
	}
	return false;
}

bool Collide(Player_t *A, Flea_t *B) {
	if (IsOverlapping(
    Sum(A->body.position, {0, 2}), // Evitamos que colisione la lengüita
    {8, 8},

    B->body.position,
    {7, 8}
  )) {

		Dead(A);
		Destruct(B);

		return true;
	}
	return false;
}

/* El scorpion no puede matar al jugador porque nunca llegará a tocarlo
bool Collide(Player_t *A, Scorpion_t *B) {
	if (IsOverlapping(
    Sum(A->body.position, {0, 2}), // Evitamos que colisione la lengüita
    {8, 8},

    B->body.position,
    {8, 8}
  )) {

		Dead(A);
		Destruct(B);

		return true;
	}
	return false;
}
  */