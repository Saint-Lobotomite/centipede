#ifndef PLAYER_HH
#define PLAYER_HH

#include "../loader.hh"

#include "../cirno.hh"
#include "body.hh"

struct Player_t {
  bool active = false;
  bool dying = false;

  uint8_t lives = 0;
  
  uint32_t score = 0;
  uint8_t rounds = 0;
  
  bool shot_active = false;
  
  Body_t shot = {
    {0}, 2,
    g_assets.player
  };
  Body_t body = {
    {0}, 0,
    g_assets.player
  };

  uint8_t field[113] = {0}; // 30 * 30 /8
};

const uint8_t kPlayer_speed = 4;
extern Player_t kPlayer_registry[3];

void UpdateTrack(Player_t *self);

void Reset(Player_t *self);

void Tick(Player_t *self);

void Shoot(Player_t *self);

void Dead(Player_t *self);

void GenerateField(Player_t *self);

void SaveField(Player_t *self);
void LoadField(Player_t *self);

#endif // PLAYER_HH