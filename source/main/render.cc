#include "render.hh"

#include "../game.hh"
#include "../loader.hh"
#include "../draw.hh"

#include "../structs/body.hh"
#include "../structs/centipede.hh"
#include "../structs/mushroom.hh"
#include "../structs/spider.hh"
#include "../structs/flea.hh"
#include "../structs/scorpion.hh"

uint8_t kBlack_RGBA[4] = {0, 0, 0, 0};
//uint8_t kDebug_RGBA[4] = {0, 150, 150, 0};

void RenderStep() {
  uint8_t i, j; // Centinelas
  
  // Mushrooms, excluding headers
  Mushroom_t *mush_ptr;
  for (j = 1; j < kTileSize.y; j++) {
    for (i = 0; i < kTileSize.x; i++) {
      mush_ptr = &kMushroom_registry[i][j];

      if (mush_ptr->active) {
        Draw(&mush_ptr->body);
      }
        
    }
  } 

  // Centipedes
  Centipede_t *centi_ptr;
  for (i = 0; i < kCentipede_registry_capacity; i++) {
    centi_ptr = &kCentipede_registry[i];

    if (centi_ptr->active) 
      Draw(&centi_ptr->body);
  }

  // Spider
  if (kSpider_registry.active)
    Draw(&kSpider_registry.body);

  // Flea
  if (kFlea_registry.active)
    Draw(&kFlea_registry.body);

  // Scorpion
  if (kScorpion_registry.active)
    Draw(&kScorpion_registry.body);

  // Player
	if (g_game.current_player != nullptr) {
  	if (g_game.current_player->active) {
			if (g_game.current_player->shot_active) 
        Draw(&g_game.current_player->shot);

			Draw(&g_game.current_player->body);
		}
	}


  // Escondemos lo que se haya dibujado en el espacio de los headers
  DrawRectangle({0,0}, {kWindowSize.x, 8}, kBlack_RGBA);

  // Headers
  for (i = 0; i < kTileSize.x; i++) {
    mush_ptr = &kMushroom_registry[i][0];

    if (mush_ptr->active) {
      Draw(&mush_ptr->body);
    }
  }

  Draw(&g_mushroom_mend);
}