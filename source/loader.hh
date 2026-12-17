#ifndef LOADER_HH
#define LOADER_HH

#include <esat/sprite.h>
#include "structs/mask.hh"
#include "structs/track.hh"

#include <esat_extra/soloud/soloud.h>
#include <esat_extra/soloud/soloud_wav.h>

extern uint8_t g_current_palette;

enum CentipedeTrackDirection {
  kCentipedeTrack_Left,
  kCentipedeTrack_DownLeft,
  kCentipedeTrack_UpLeft,
  kCentipedeTrack_Right,
  kCentipedeTrack_DownRight,
  kCentipedeTrack_UpRight,
  kCentipedeTrack_Down,
  kCentipedeTrack_Up
};

const int kCentipedeSheetInfo[8][3] = {
  { 0, 0, 8 }, // Left // Donde esta, cuanto mide
  { 6, 1, 2 }, // DL
  { 4, 1, 2 }, // UL
  { 8, 0, 8 }, // R
  { 14, 1, 2 }, // DR
  { 12, 1, 2 }, // UR
  { 0, 1, 4 }, // D
  { 8, 1, 4 } // U
};

extern SoLoud::Soloud g_audio;

struct Assets_t {
  esat::SpriteHandle palette;

  // Tracks

  Track_t text;

  Track_t player;
  Track_t mushroom[2];

  Track_t centipede[16];
  Track_t spider;
  Track_t flea;
  Track_t scorpion;

  Track_t score;

  Track_t explosion;
  Track_t player_explosion;

  // Sounds

  SoLoud::Wav sound_bonus;
  SoLoud::Wav sound_shot;

  SoLoud::Wav sound_explosion;
  SoLoud::Wav sound_mend; // Bucle de 10 frames: la reparacion de setas
  SoLoud::Wav sound_death;
  
  SoLoud::Wav sound_feet;
  SoLoud::Wav sound_flea;
  SoLoud::Wav sound_spider;
  SoLoud::Wav sound_scorpion;
};

extern Assets_t g_assets;

void LoadAssets();
void ReleaseAssets();

void ReadPalette(uint8_t i, uint8_t out_RGBA[4]);

#endif // LOADER_HH