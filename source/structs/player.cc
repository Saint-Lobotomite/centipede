#include "player.hh"

#include <math.h>
#include <stdio.h>

#include <esat/input.h>
#include <esat/input.h>

#include "../game.hh"
#include "../loader.hh"

#include "../collision-handler.hh"
#include "mushroom.hh"
#include "centipede.hh"


Player_t kPlayer_registry[3] = {};

void Dead(Player_t *self) {
	self->dying = true;

	self->body.position.x -= 4;

	self->body.track_tick = 0;
	self->body.track = g_assets.player_explosion;
}

void UpdateTrack(Player_t *self) {
  self->body.track_tick = self->shot_active;
}


void Tick(Player_t *self) {
	// Update Shot
	if (self->shot_active) {
		Move(&self->shot, {0, -8});
	
		if (BoundaryClamp(&self->shot)) {

			self->shot_active = false;
			UpdateTrack(self);

		} else {
			// Check colisiones

			Mushroom_t *mush = GetMushroom(self->shot.position);

			if (mush) {
				Damage(mush);
				self->shot_active = false;
				UpdateTrack(self);
			}
			
		}
	}

	// Update Player
	Vector2_t old_pos;

  Vector2_t new_pos = {
		(int)esat::MousePositionX(),
    (int)esat::MousePositionY()
  };
	
  new_pos = Div(new_pos, kPixelScale);
	
	new_pos.x -= 3;
	new_pos.y -= 3;

	double magnitude;

	double delta[2];
	
  for (int i = kPlayer_speed; i > 0; i--) {
		old_pos = self->body.position;

		delta[0] = double(new_pos.x - old_pos.x);
		delta[1] = double(new_pos.y - old_pos.y);

    if (delta[0] == 0 && delta[1] == 0) { i = 0; }
    else {

      magnitude = sqrt(
				delta[0] * delta[0]
				+ delta[1] * delta[1]
			);
			delta[0] /= magnitude;
			delta[1] /= magnitude;

			self->body.position.x += (int)round(delta[0]);
			if (IsMushroomBlocked(self)) 
				self->body.position.x = old_pos.x;

			self->body.position.y += (int)round(delta[1]);
			if (IsMushroomBlocked(self)) 
				self->body.position.y = old_pos.y;

			self->body.position.x = clamp(self->body.position.x, 0, kWindowSize.x - 8);
			self->body.position.y = clamp(self->body.position.y + 2, kPlayableBounds.x, kPlayableBounds.y) - 2;
    }
	}

	
}

void Shoot(Player_t *self) {
	
	if (!self->shot_active) {
		self->shot.position = Sum(
			self->body.position,
			{ 3, 2 }
		);
		
		self->shot_active = true;
		
		UpdateTrack(self);
	}
}