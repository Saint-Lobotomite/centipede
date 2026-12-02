#ifndef SCORE_HH
#define SCORE_HH

#include "cirno.hh"

struct ScoreboardEntry_t {
	char name[4]; // Contiene el string ender \0
	uint32_t score = 0;
};

extern uint32_t g_highestscore;
extern ScoreboardEntry_t g_scoreboard[8];

void PlaceInScoreboard(ScoreboardEntry_t entry);
void Score(uint32_t n);

void PutScoreboard();

#endif // SCORE_HH