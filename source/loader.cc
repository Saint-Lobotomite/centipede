#include <stdio.h>

#include "loader.hh"

#include "cirno.hh"


extern uint8_t g_current_palette = 0;

SoLoud::Soloud g_audio;

Assets_t g_assets = {};

void LoadAssets() {
  int i, j; // Iteradores
  uint8_t length;

  g_assets.palette = esat::SpriteFromFile("../../assets/sprites/palette.png");

  // ------------------------------------- TRACKS

  // Screen Text
  Track_t *text_track = &g_assets.text;
  length = 38;

  text_track->length = length; 
  for (i = 0; i < length; i++) {
    FromFile(&text_track->frame[i], "../../assets/sprites/text.png",
      { i * 8, 0 }, { 8, 8 }
    );
  }

  // Player
  Track_t *plr_track = &g_assets.player;
  plr_track->length = 3;
  for (i = 0; i < 2; i++) {
    FromFile(&plr_track->frame[i], "../../assets/sprites/player.png",
      { i * 7, 0 }, { 7, 10 }
    );
  }
  FromFile(&plr_track->frame[2], "../../assets/sprites/player.png",
    { 14, 0 }, { 1, 6 }
  );
  
  // Centipede
  Track_t *centi_track;
  Track_t *centibody_track;
  for (i = 0; i < 8; i++) {
    length = kCentipedeSheetInfo[i][2];

    centi_track = &g_assets.centipede[i];
    centibody_track = &g_assets.centipede[i + 8];

    centi_track->length = length;
    centibody_track->length = length;

    for (j = 0; j < length; j++) {
      FromFile(&centi_track->frame[j], "../../assets/sprites/centipede.png",
       { (j + kCentipedeSheetInfo[i][0]) * 8, kCentipedeSheetInfo[i][1] * 8 },
       { 8, 8 }
      );

      FromFile(&centibody_track->frame[j], "../../assets/sprites/centipede.png",
       { (j + kCentipedeSheetInfo[i][0]) * 8, (kCentipedeSheetInfo[i][1] + 2) * 8 },
       { 8, 8 }
      );
    }
  }

  // Spider
  Track_t *spider_track = &g_assets.spider;
  length = 8;
  spider_track->length = length;
  for (i = 0; i < length; i++) {
    FromFile(&spider_track->frame[i], "../../assets/sprites/spider.png",
      { i * 16, 0 }, { 16, 8 }
    );
  }

  // Flea
  Track_t *flea_track = &g_assets.flea;
  length = 4;
  flea_track->length = length;
  for (i = 0; i < length; i++) {
    FromFile(&flea_track->frame[i], "../../assets/sprites/flea.png",
      { i * 9, 0 }, { 9, 8 }
    );
  }

  // Scorpion
  Track_t *scorpion_track = &g_assets.scorpion;
  length = 4;
  scorpion_track->length = length;
  for (i = 0; i < length; i++) {
    FromFile(&scorpion_track->frame[i], "../../assets/sprites/scorpion.png",
      { i * 16, 0 }, { 16, 8 }
    );
  }


  // Mushroom
  Track_t *mush_track = &g_assets.mushroom[0];
  Track_t *pmush_track = &g_assets.mushroom[1];
  length = 4;

  mush_track->length = length;
  pmush_track->length = length;

  for (i = 0; i < length; i++) {
    FromFile(&mush_track->frame[i], "../../assets/sprites/mushroom.png",
      { i * 8, 0}, { 8, 8 }
    );

    FromFile(&pmush_track->frame[i], "../../assets/sprites/mushroom.png",
      { i * 8, 8}, { 8, 8 }
    );
  }

  // Score text
  Track_t *score_track = &g_assets.score;
  length = 3;
  score_track->length = length;
  for (i = 0; i < length; i++) {
    FromFile(&score_track->frame[i], "../../assets/sprites/score.png",
      { i * 16, 0 }, { 16, 8 }
    );
  }

  // Explosion
  Track_t *expl_track = &g_assets.explosion;
  length = 6;
  expl_track->length = length;
  for (i = 0; i < length; i++) {
    FromFile(&expl_track->frame[i], "../../assets/sprites/explosion.png",
      { i * 8, 0 }, { 8, 8 }
    );
  }

  // Player Explosion
  expl_track = &g_assets.player_explosion;
  length = 8;
  expl_track->length = length;
  for (i = 0; i < length; i++) {
    FromFile(&expl_track->frame[i], "../../assets/sprites/player-explosion.png",
      { i * 16, 0 }, { 16, 8 }
    );
  }



  // ------------------------------------- SOUNDS

  g_assets.sound_bonus.load("../../assets/sounds/bonus_life.wav");
  g_assets.sound_shot.load("../../assets/sounds/shot.wav");

  g_assets.sound_explosion.load("../../assets/sounds/explosion.wav");
  g_assets.sound_mend.load("../../assets/sounds/mend.wav");
  g_assets.sound_mend.setLooping(true);
  g_assets.sound_death.load("../../assets/sounds/player_death.wav");
  
  g_assets.sound_feet.load("../../assets/sounds/feet.wav");
  g_assets.sound_flea.load("../../assets/sounds/flea.wav");

  g_assets.sound_spider.load("../../assets/sounds/spider.wav");
  g_assets.sound_spider.setLooping(true);
  g_assets.sound_scorpion.load("../../assets/sounds/scorpion.wav");
  g_assets.sound_scorpion.setLooping(true);
}

void ReadPalette(uint8_t i, uint8_t out_RGBA[4]) {
  esat::SpriteGetPixel(g_assets.palette, i, g_current_palette, out_RGBA);
}

void ReleaseAssets() {
  esat::SpriteRelease(g_assets.palette);
}