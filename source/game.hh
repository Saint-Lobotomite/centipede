#ifndef GAME_HH
#define GAME_HH 1

#include "cirno.hh"
#include "structs/body.hh"
#include "structs/player.hh"

enum GameState {
	kGameState_Menu,
	kGameState_Game,
	kGameState_GameOver
};

const uint8_t kTargetFps = 60;

const unsigned int g_bonus_interval = 12000;

const int kPixelScale = 3;

const Vector2_t kTileSize = {30, 32};
const Vector2_t kWindowSize = {
	kTileSize.x * 8, 
	kTileSize.y * 8
};
const Vector2_t kPlayableBounds = {
	(kTileSize.y - 5) *8,
	(kTileSize.y - 1) *8
};
const Vector2_t kAttractBounds = {
	(kTileSize.y - 6) *8,
	(kTileSize.y - 2) *8
};


extern unsigned int g_tick; // Tick del programa
extern Body_t g_mushroom_mend; // Efecto

extern char g_initial_input[3];
extern uint8_t g_current_initial_input;

struct Game_t {
	GameState state = kGameState_Menu;
	bool multiplayer = false;

	bool paused = false;

	uint8_t credits = 0;

	unsigned int tick = 0; // Tick del juego, no avanza si esta pausado

	uint8_t current_player_n = 0;
	Player_t *current_player = nullptr;

	Vector2_t player_delta = {0, 0};
};

extern Game_t g_game;



void PutMenu();
void PutCredits();

void UpdateLivesCounter();

void TakeLife();
void GiveLife();

bool ShouldSwitchPlayers();
void SwitchToPlayer(uint8_t i);


#endif // GAME_HH