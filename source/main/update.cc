#include <esat/input.h>

#include <stdio.h>

#include "update.hh"
#include "../loader.hh"

#include "../game.hh"
#include "../screen-text.hh"
#include "../collision-handler.hh"
#include "../score.hh"

#include "../structs/mushroom.hh"
#include "../structs/player.hh"
#include "../structs/centipede.hh"
#include "../structs/spider.hh"
#include "../structs/flea.hh"
#include "../structs/scorpion.hh"


// Reinicia o inicializa la araña
static void ResetSpider() {
  Spider_t *spider;
  Construct(&spider);
}


void UpdateStep() {
  g_tick++; g_game.tick++;

  if (esat::IsKeyDown('C')) g_game.credits++;
  //if (esat::IsKeyDown('K')) g_current_palette = (g_current_palette+1) % 14;

 	switch (g_game.state) {
		case kGameState_Menu:			Menu_Routine();     break;
    case kGameState_GameOver:	GameOver_Routine();	break;
    default:									Game_Routine();     break;
  }
}


// Estado de la pantalla de game over
bool g_gameover_initials = false; // true: hay que pedir las iniciales
uint32_t g_gameover_tick = 0;

// Cuando acaba el game over del jugador actual (con o sin iniciales)
void Finish_GameOver() {
  g_game.current_player->score = 0; // Limpiamos sin actualizar el valor en pantalla

	if (g_game.multiplayer) {
		if (kPlayer_registry[0].lives == 0 
			&& kPlayer_registry[1].lives == 0) {
			Start_Menu_Routine();
		} else { // La partida continua para el siguiente jugador

			g_game.state = kGameState_Game;

			SwitchToPlayer(!g_game.current_player_n);

			g_game.current_player->active = false;

			SpreadCentipedes(g_game.current_player->rounds);
			ResetSpider();
			Destruct(&kFlea_registry);
      Destruct(&kScorpion_registry);

			g_game.tick = 0; // Para que anuncie el siguiente jugador

		}
	} else {
		Start_Menu_Routine(); // Si estamos en GameOver y solo hay un jugador, la partida se acaba
	}
}

void Start_GameOver_Routine() {
	g_game.state = kGameState_GameOver;
	
  g_game.current_player->active = false;
  ClearCentipedes();

	PutText("1 coin 1 play", 8, 12);

	if (g_game.current_player_n) {
		PutText("player 2", 11, 14);
	} else {
		PutText("player 1", 11, 14);
	}

	PutText("game over", 12, 15);

	g_gameover_tick = 0;

	// Solo se piden iniciales si la puntuacion entra en el marcador
	g_gameover_initials = 
		g_game.current_player->score > g_scoreboard[7].score;

	if (g_gameover_initials) {
		PutText("great score", 10, 17);
		PutText("enter your initials", 6, 18);

		g_current_initial_input = 0;
		g_initial_input[0] = 0;
		g_initial_input[1] = 36; // espacio
		g_initial_input[2] = 36;

		PutChar('a', 13, 20);
	}
}

void GameOver_Routine() {
	if (!g_gameover_initials) { 
		// Sin marcador: solo el mensaje durante 4 segundos, como la recreativa
		g_gameover_tick++;

		if (g_gameover_tick >= 4 * 60) Finish_GameOver();

		return;
	}

	char* slot = &(g_initial_input[g_current_initial_input]);

	if (esat::IsSpecialKeyDown(esat::kSpecialKey_Up)) {
		(*slot) = (*slot)+1;
		if (*slot > 36) *slot = 0;

		PutChar(InitialInputMap(*slot), 13 + g_current_initial_input, 20, true);
	}

	if (esat::IsSpecialKeyDown(esat::kSpecialKey_Down)) {
		(*slot) = (*slot)-1;
		if (*slot < 0) *slot = 36;

		PutChar(InitialInputMap(*slot), 13 + g_current_initial_input, 20, true);
	}

	if (esat::IsSpecialKeyDown(esat::kSpecialKey_Enter)) {
		g_current_initial_input++;

		if (g_current_initial_input > 2) { // Fin

			ScoreboardEntry_t entry = {};

			entry.score = g_game.current_player->score;
			for (uint8_t i = 0; i < 3; i++) {
				entry.name[i] = InitialInputMap(g_initial_input[i]);
			}

			PlaceInScoreboard(entry);

			Finish_GameOver();
		}
	}
}


void Start_Menu_Routine() {
	g_centipede_spawner_tick = -1;
	g_centipede_spawner_c = 0;
  g_playerdead_sub_tick = 0;
  g_game.multiplayer = false;
	g_game.state = kGameState_Menu;

  ClearCentipedes();
  ClearMushrooms();

  kPlayer_registry[2] = {};

	SwitchToPlayer(2); // 3

  GenerateField(g_game.current_player);
  LoadField(g_game.current_player);

  SpreadCentipedes(g_game.current_player->rounds);
  ResetSpider();
  Destruct(&kFlea_registry);
  Destruct(&kScorpion_registry);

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
	g_centipede_spawner_tick = -1;
	g_centipede_spawner_c = 0;
  g_playerdead_sub_tick = 0;
  g_mushroom_mend.position = {-8, -8};
  g_mushroom_mend.track_tick = 5;

  ClearCentipedes();
  ClearMushrooms();
 
  kPlayer_registry[0] = {};
  kPlayer_registry[1] = {};

  kPlayer_registry[0].lives = 3;
  kPlayer_registry[1].lives = 3;

	SwitchToPlayer(0); // jugador 1

  GenerateField(&kPlayer_registry[0]);
  GenerateField(&kPlayer_registry[1]);

  SpreadCentipedes(0);
  ResetSpider();
  Destruct(&kFlea_registry);
  Destruct(&kScorpion_registry);

  g_game.current_player->active = false;

  g_game.tick = 0;

  g_game.multiplayer = multiplayer;
	g_game.state = kGameState_Game;
}


void Game_Routine() {
  if (g_game.tick <= 150) { // Anuncia el jugador

    if (g_game.tick == 1) {
      if (g_game.multiplayer) {

				if (g_game.current_player_n == 0) {
					PutText("start player 1", 8, 15);
				} else {
					PutText("start player 2", 8, 15);
				}
      } else {
				g_game.tick = 149;
			}
    }
    
    if (g_game.tick == 150) { // 2.5 segs
      LoadField(g_game.current_player);
      UpdateLivesCounter();

      Reset(g_game.current_player); // active = true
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
		g_centipede_spawner_tick = -1;
		g_centipede_spawner_c = 0;

    g_world_sub_tick--;
    
    if (g_world_sub_tick == 0) {
      g_world_sub_tick = 60;

      g_game.current_player->rounds++;

      SpreadCentipedes(g_game.current_player->rounds);

      g_current_palette = (g_current_palette+1) % 14;
    }
  } else {
		if (g_centipede_spawner_tick >= 0) {
			g_centipede_spawner_tick--;

			if (g_centipede_spawner_tick == 0 ) {

				g_centipede_spawner_tick = 192 - (++g_centipede_spawner_c * 8);
				g_centipede_spawner_c = min(g_centipede_spawner_c, 11);

				Centipede_t *buddy = nullptr;
				Construct(&buddy);

				if (buddy) {
					buddy->speed = 4;
					buddy->hdir = 1;
					buddy->body.position = {0, kPlayableBounds.x - 8};
				}

			}

		}
	}

  UpdateCritters();

}

// Lo que pasa cuando el jugador esta muerto
// y cambia el jugador
unsigned int g_playerdead_sub_tick = 0;
static SoLoud::handle g_mend_handle = 0; // Sonido en bucle de la reparacion de setas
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

            // Un solo sonido en bucle: las explosiones quedan a 10 frames exactos
            if (!g_audio.isValidVoiceHandle(g_mend_handle))
              g_mend_handle = g_audio.play(g_assets.sound_mend);

          }
          
        }
      }

      if (!affected) { // Respawn
        g_audio.stop(g_mend_handle);
        g_mushroom_mend.position = {-8, -8};

        ClearCentipedes();
        ResetSpider();
        Destruct(&kFlea_registry);
        Destruct(&kScorpion_registry);

				g_game.current_player->dying = false;

				g_game.current_player->body.track = g_assets.player;
				g_game.current_player->body.track_tick = 0;
        
				g_playerdead_sub_tick = 0;

				g_centipede_spawner_tick = -1;
				g_centipede_spawner_c = 0;

				TakeLife(); // No hace nada con el jugador del menu (el 3)

				if (g_game.current_player_n != 2 && g_game.current_player->lives == 0) {
					Start_GameOver_Routine(); // 0 vidas = muelto
				} else {
					if (ShouldSwitchPlayers()) {

						SwitchToPlayer(!g_game.current_player_n);
						g_game.current_player->active = false;
						g_game.tick = 0;

					} else {
						Reset(g_game.current_player); // active = true
					}

					SpreadCentipedes(g_game.current_player->rounds);
				}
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

  // Spider
  if (kSpider_registry.active) {
    if (!kSpider_registry.dying) {
      if (g_game.current_player->shot_active)
        ShotCollide(g_game.current_player, &kSpider_registry);

      if (!kSpider_registry.dying)
        Collide(g_game.current_player, &kSpider_registry);
    }

    // Collide puede haberla destruido (ha matado al jugador)
    if (kSpider_registry.active)
      Tick(&kSpider_registry);
  }

  // Flea
  if (FleaCanSpawn()) {
    Flea_t *flea;
    Construct(&flea);
  }

  if (kFlea_registry.active) {
    if (!kFlea_registry.dying) {
      if (g_game.current_player->shot_active)
        ShotCollide(g_game.current_player, &kFlea_registry);

      if (!kFlea_registry.dying)
        Collide(g_game.current_player, &kFlea_registry);
    }

    // Collide puede haberla destruido (ha matado al jugador)
    if (kFlea_registry.active)
      Tick(&kFlea_registry);
  }


  // Scorpion
  if (ScorpionCanSpawn()) {
    Scorpion_t *scorp;
    Construct(&scorp);
  }

  if (kScorpion_registry.active) {
    if (!kScorpion_registry.dying) {
      if (g_game.current_player->shot_active)
        ShotCollide(g_game.current_player, &kScorpion_registry);
    }

    // Collide puede haberla destruido (ha matado al jugador)
    if (kScorpion_registry.active)
      Tick(&kScorpion_registry);
  }
}

// Input del juego
void UpdateInput() {
  if (esat::IsKeyPressed(' ')) Shoot(g_game.current_player);
  
  Vector2_t mouse = Div(
    { (int)esat::MousePositionX(), (int)esat::MousePositionY() },
    kPixelScale
  );

  // Ajustado para que el mouse este en el centro del jugador
  mouse.x -= 3;
  mouse.y -= 3;

  g_game.player_delta = Sub(mouse, g_game.current_player->body.position);
}

// Autoplay del menu
void UpdateAutoPlay() {
  static char hdir = 1;
  static char vdir = 1;

  Shoot(g_game.current_player);

  Vector2_t pos = g_game.current_player->body.position;

  if (pos.x <= 20) hdir = 1;
  else if (pos.x >= kWindowSize.x - 28) hdir = -1;

  if (pos.y <= kAttractBounds.x - 2) vdir = 1;
  else if (pos.y >= kAttractBounds.y - 2) vdir = -1;

  // Si hay una seta justo delante en algun eje, rebota en ese eje 
  // (misma comprobacion que hace Tick(Player_t*); primero x y luego en y, con la x nueva)
  Player_t *player = g_game.current_player;

  player->body.position = { pos.x + hdir, pos.y };
  bool blocked_x = IsMushroomBlocked(player);

  player->body.position = { blocked_x ? pos.x : pos.x + hdir, pos.y + vdir };
  bool blocked_y = IsMushroomBlocked(player);

  player->body.position = pos;

  if (blocked_x) hdir = -hdir;
  if (blocked_y) vdir = -vdir;

  // El jugador se para por 128f y continua por 128f
  if (g_game.tick & 0x80)
    g_game.player_delta = {0, 0};
  else
    g_game.player_delta = {hdir, vdir};
}