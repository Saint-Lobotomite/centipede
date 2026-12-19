#include <esat/window.h>
#include <esat/time.h>
#include <esat/draw.h>
#include <esat/input.h>

#include <stdio.h>
#include <stdlib.h>
#include <time.h>


#include "../game.hh"
#include "../loader.hh"
#include "update.hh"
#include "render.hh"
#include "../score.hh"

#include "../structs/centipede.hh" // TEMP
#include "../structs/mushroom.hh"
#include "../structs/player.hh"
#include "../screen-text.hh"

int esat::main(int argc, char **argv) {
	srand(time(NULL));

	double last_time;
	double current_time;

	esat::WindowInit(
		kWindowSize.x * kPixelScale,
		kWindowSize.y * kPixelScale
	);

	g_audio.init();

	WindowSetMouseVisibility(true);

	LoadAssets();


	PutNumber(g_highestscore, 12, 0);

	PutNumber(0, 0, 0);
	PutNumber(0, kTileSize.x-6, 0);


	g_mushroom_mend.position = Vector2_t{-8, -8};
	g_mushroom_mend.track = g_assets.explosion;
	g_mushroom_mend.track_tick = 5;


	kPlayer_registry[2] = {}; // Jugador 3

  // Para que puedan aparecer otros enemigos
  kPlayer_registry[2].score = 10000; 
  kPlayer_registry[2].rounds = 1;

	Start_Menu_Routine();

	while(
		esat::WindowIsOpened() 
		&& !esat::IsSpecialKeyDown(esat::kSpecialKey_Escape)
	) {
		last_time = esat::Time();
		
		// Game logic
		UpdateStep();

		esat::DrawBegin();
		esat::DrawClear(0,0,0);
		esat::DrawSetStrokeColor(0,0,0,0);

		// Render
		RenderStep();

		esat::DrawEnd();
		esat::WindowFrame();

    do{
        current_time = esat::Time();
    } while(current_time - last_time <= 1000.0 / kTargetFps);
	}

	g_audio.deinit();
	esat::WindowDestroy();

	ReleaseAssets();

	return 0;
}