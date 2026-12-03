#include "game.hh"

#include "screen-text.hh"
#include "score.hh"
#include "loader.hh"

#include "structs/mushroom.hh"

unsigned int g_tick = 0;

char[4] g_initial_input = {0,0,0,0};

Body_t g_mushroom_mend;

Game_t g_game = {
	kGameState_SinglePlayer,

	false,
	0, // tick
	0, // credits
	0, // cplayer
	&kPlayer_registry[0]
};

void PutMenu() {
	PutScoreboard();

	PutText("1 coin 1 play", 8, 12);

	PutText("bonus every", 7, 14);
	PutNumber(g_bonus_interval, 18, 14);

	PutText("C1980 atari", 9, kTileSize.y-1);

	PutCredits();
}

void PutCredits() {
	if (g_game.credits > 0) {
		PutText("credits", 10, 13);
    PutTinyNumber(g_game.credits, 18, 13);
	}
}

void SwitchToPlayer(uint8_t i) {
	SaveField(g_game.current_player); // El loading esta en update.cc
	ClearMushrooms();

	g_game.current_player_n = i;
	g_game.current_player = &kPlayer_registry[i];

	g_game.current_player->active = true;
	g_game.current_player->dying = false;

	UpdateTrack(g_game.current_player);

	g_game.current_player->body.position = {
		kWindowSize.x / 2, kPlayableBounds.y
	};
}


void UpdateLivesCounter() {
	int i;
	if (g_game.current_player_n == 0) {
		for (i = 0; i < 6; i++) {
			Destruct(&kMushroom_registry[6+i][0]);
		}

		for (i = 0; i < g_game.current_player->lives; i++) {
			PutChar('P', 6+i, 0);
		}
	} else if (g_game.current_player_n == 1) {
		for (i = 0; i < 6; i++) {
			Destruct(&kMushroom_registry[kTileSize.x-12+i][0]);
		}

		for (i = 5; i >= (6 - g_game.current_player->lives); i--) {
			PutChar('P', kTileSize.x-12+i, 0);
		}
	}

}

void TakeLife() {
	if (g_game.current_player_n != 2) {
		g_game.current_player->lives = 
			clamp(g_game.current_player->lives-1, 0, 6);

		UpdateLivesCounter();
	}
}

void GiveLife() {
	if (g_game.current_player_n != 2) {
		g_game.current_player->lives = 
			clamp(g_game.current_player->lives+1, 0, 6);

		UpdateLivesCounter();
	}
}