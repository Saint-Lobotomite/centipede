#include "game.hh"

#include "screen-text.hh"
#include "score.hh"
#include "loader.hh"

#include "structs/mushroom.hh"

unsigned int g_tick = 0;

char g_initial_input[3] = {0}; // no son caracteres
uint8_t g_current_initial_input = 0;

Body_t g_mushroom_mend;

Game_t g_game = {
	kGameState_Menu,
	false,
	false, // paused, nunca usado?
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


bool ShouldSwitchPlayers() {
	if (g_game.multiplayer) {
		if (g_game.current_player_n == 0) {
			return kPlayer_registry[1].lives > 0;
		} else {
			return kPlayer_registry[0].lives > 0;
		}
	} else {
		return false;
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

	Score(0); // Actualiza el score. Si en pantalla queda el score de la partida anterior, lo pone a cero otra vez
}


void UpdateLivesCounter() {
	int i;

	// 0 vidas = muerto. El contador muestra las de reserva (vidas - 1),
	// igual que la recreativa: con 0 iconos todavia estas jugando la ultima
	int spare = (g_game.current_player->lives > 0)
		? g_game.current_player->lives - 1 : 0;

	if (g_game.current_player_n == 0) {
		for (i = 0; i < 6; i++) {
			Destruct(&kMushroom_registry[6+i][0]);
		}

		for (i = 0; i < spare; i++) {
			PutChar('P', 6+i, 0);
		}
	} else if (g_game.current_player_n == 1) {
		for (i = 0; i < 6; i++) {
			Destruct(&kMushroom_registry[kTileSize.x-12+i][0]);
		}

		for (i = 5; i >= (6 - spare); i--) {
			PutChar('P', kTileSize.x-12+i, 0);
		}
	}

}

void TakeLife() {
	if (g_game.current_player_n != 2) {
		g_game.current_player->lives = 
			clamp(g_game.current_player->lives-1, 0, 7); // 7 = 6 de reserva + la actual

		UpdateLivesCounter();
	}
}

void GiveLife() {
	if (g_game.current_player_n != 2) {
		g_game.current_player->lives = 
			clamp(g_game.current_player->lives+1, 0, 7); // 7 = 6 de reserva + la actual

		UpdateLivesCounter();

	  g_audio.play(g_assets.sound_bonus);
	}
}