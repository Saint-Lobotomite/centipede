#include <esat/input.h>

#include <stdio.h>

#include "update.hh"
#include "../loader.hh"

#include "../game.hh"
#include "../screen-text.hh"
#include "../collision-handler.hh"
#include "../score.hh"

#include "../structs/mushroom.hh"
#include "../structs/centipede.hh"
#include "../structs/player.hh"


void UpdateStep() {
  g_tick++;
  g_game.tick++;

  if (esat::IsKeyDown('C')) g_game.credits++;
  //if (esat::IsKeyDown('K')) g_current_palette = (g_current_palette+1) % 14;

  if (g_game.current_player_n == 2)
    Menu_Routine();
  else
    Game_Routine();
}


void Start_GameOver_Routine() {
  g_game.current_player->active = false;
  ClearCentipedes();

	PutText("1 coin 1 play", 8, 12);

	if (g_game.state == kGameState_MultiPlayer) {
		if (g_game.current_player_n) {
			PutText("player 2", 11, 14);
		} else {
			PutText("player 1", 11, 14);
		}
	}

	PutText("game over", 12, 15);

	PutText("great score", 10, 17);
	PutText("enter your initials", 6, 18);
}


void Start_Menu_Routine() {
  g_playerdead_sub_tick = 0;
  g_game.state = kGameState_SinglePlayer;

  ClearCentipedes();
  ClearMushrooms();

  kPlayer_registry[2] = {};

	SwitchToPlayer(2); // 3

  GenerateField(g_game.current_player);
  LoadField(g_game.current_player);

  SpreadCentipedes(g_game.current_player->rounds % 12);

  g_game.current_player->body.position = {0, (kTileSize.y - 2)*8};

  PutMenu();

  PutNumber(g_highestscore, 12, 0);
}

void Menu_Routine() {
  if (g_game.current_player->dying)
      PlayerDead_Subroutine();
  else {
    UpdateAutoPlay();

    Tick(g_game.current_player);

    World_Subroutine();
  }

  if (esat::IsKeyDown('C'))
    PutCredits();

  if (esat::IsKeyDown('1') && g_game.credits >= 1) {
    Start_Game_Routine(false);
    g_game.credits--;
  } else if (esat::IsKeyDown('2') && g_game.credits >= 2) {
    Start_Game_Routine(true);
    g_game.credits -= 2;
  }
}



void Start_Game_Routine(bool multiplayer) {
  // Por si acaso
  g_playerdead_sub_tick = 0;
  g_mushroom_mend.position = {-8, -8};
  g_mushroom_mend.track_tick = 5;

  ClearCentipedes();
  ClearMushrooms();
 
  kPlayer_registry[0] = {};
  kPlayer_registry[1] = {};

  kPlayer_registry[0].lives = 2;
  kPlayer_registry[1].lives = 2;

	SwitchToPlayer(0); // jugador 1

  GenerateField(&kPlayer_registry[0]);
  GenerateField(&kPlayer_registry[1]);

  SpreadCentipedes(0);

  g_game.current_player->active = false;

  g_game.tick = 0;

  g_game.state = 
    multiplayer? kGameState_MultiPlayer : kGameState_SinglePlayer;
}


void Game_Routine() {
  if (g_game.tick <= 150) { // Anuncia el jugador

    if (g_game.tick == 1) {
      if (g_game.state == kGameState_MultiPlayer) {
        if (g_game.current_player_n == 0)
          PutText("start player 1", 8, 15);
        else
          PutText("start player 2", 8, 15);
      } else {
				g_game.tick = 149;
			}
    }
    
    if (g_game.tick == 150) { // 2.5 segs
      LoadField(g_game.current_player);
      UpdateLivesCounter();

      g_game.current_player->active = true;
    }

  } else { // El resto del comportamiento

    if (g_game.current_player->dying)
      PlayerDead_Subroutine();
    else {
      UpdateInput();

      Tick(g_game.current_player);

      World_Subroutine();
    }

  }

}



// Subrutinas

unsigned int g_world_sub_tick = 60;
void World_Subroutine() {
  bool centi_dead = true;
  
  for (uint8_t i = 0; i < kCentipede_registry_capacity && centi_dead; i++) {
    if (kCentipede_registry[i].active) centi_dead = false;
  }

  if (centi_dead) {
    g_world_sub_tick--;
    
    if (g_world_sub_tick == 0) {
      g_world_sub_tick = 60;

      g_game.current_player->rounds++;

      SpreadCentipedes(g_game.current_player->rounds % 12);

      g_current_palette = (g_current_palette+1) % 14;
    }
  };

  UpdateCritters();

}

// Lo que pasa cuando el jugador esta muerto
// Cambia el jugador
unsigned int g_playerdead_sub_tick = 0;
void PlayerDead_Subroutine() {
  if (g_playerdead_sub_tick < 8*4)
    g_game.current_player->body.track_tick = g_playerdead_sub_tick/4;

  if (g_playerdead_sub_tick == 8*4)
    g_game.current_player->active = false;

  if (g_playerdead_sub_tick > 8*8) { // Reparar setas

    if (g_mushroom_mend.track_tick == 5) { // Fin del la animacion

      bool affected = false;
      Mushroom_t *mush_ptr;

      for (uint8_t i = 0; i < kTileSize.x && !affected; i++) {
        for (int j = kTileSize.y - 2; j > 0 && !affected; j--) {
          mush_ptr = &kMushroom_registry[i][j];

          if (
            mush_ptr->active
            && (mush_ptr->poisoned || mush_ptr->health < 4)
          ) {

            g_mushroom_mend.track_tick = 0;
            g_mushroom_mend.position = mush_ptr->body.position;

            Score(5);

            mush_ptr->health = 4;
            mush_ptr->poisoned = false;
            UpdateTrack(mush_ptr);

            affected = true;

          }
          
        }
      }

      if (!affected) { // Respawn
        g_mushroom_mend.position = {-8, -8};

        ClearCentipedes();
        
        TakeLife();

        g_game.current_player->dying = false;

        g_game.current_player->body.track = g_assets.player;
        g_game.current_player->body.track_tick = 0;

        if (g_game.state == kGameState_MultiPlayer) {

          SwitchToPlayer(!g_game.current_player_n);
          g_game.current_player->active = false;
          g_game.tick = 0;

        } else {
          g_game.current_player->active = true;
        }

        SpreadCentipedes(g_game.current_player->rounds % 12);

        g_playerdead_sub_tick = 0;
      }


    } else { // Animacion en marcha
      if (g_playerdead_sub_tick % 2 == 0)
        g_mushroom_mend.track_tick++;
    }

  }

  g_playerdead_sub_tick++;
}


// Updates

void UpdateCritters() {
  uint8_t i; // Centinelas

  
  // Centipedes
  Centipede_t *centi_ptr;
  

  for (i = 0; i < kCentipede_registry_capacity; i++) {
    centi_ptr = &kCentipede_registry[i];

    if (centi_ptr->active) {
      if (!centi_ptr->dying && g_game.current_player->shot_active)
        ShotCollide(g_game.current_player, centi_ptr);

      if (!centi_ptr->dying)
      Collide(g_game.current_player, centi_ptr);

      if (g_game.tick % 2 == 0
        && !centi_ptr->tailing)
        Tick(centi_ptr);
    }
  }




}


void UpdateInput() {
  if (esat::IsKeyDown(' ')) Shoot(g_game.current_player);
  
  // Delta del jugador
}

// Autoplay del menu
void UpdateAutoPlay() {
  Shoot(g_game.current_player);
}