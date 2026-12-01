#include "score.hh"

#include "cirno.hh"
#include "screen-text.hh"
#include "game.hh"

unsigned int g_highestscore = 16543;

ScoreboardEntry_t g_scoreboard[8] = {
  {"ejd", 16543},
  {"dft", 15432},
  {"cad", 14320},
  {"dcb", 13210},
  {"ed ", 13010},
  {"dew", 12805},
  {"dfw", 12201},
  {"gjr", 12102}
};

void PlaceInScoreboard(ScoreboardEntry_t entry) {
  ScoreboardEntry_t *placed;
  unsigned int aux = 0;
  char caux = ' ';

  for (uint8_t i = 0; i < 8; i++) {
    placed = &g_scoreboard[i];

    if (placed->score < entry.score) {
      aux = placed->score;
      placed->score = entry.score;
      entry.score = aux;

      caux = placed->name[0];
      placed->name[0] = entry.name[0];
      entry.name[0] = caux;

      caux = placed->name[1];
      placed->name[1] = entry.name[1];
      entry.name[1] = caux;

      caux = placed->name[2];
      placed->name[2] = entry.name[2];
      entry.name[2] = caux;
    }

  }

  g_highestscore = g_scoreboard[0].score;
}

void Score(unsigned int n) {
  if (g_game.current_player_n != 2) {
    uint8_t old = g_game.current_player->score;

    g_game.current_player->score += n;

    if (old % g_bonus_interval > g_game.current_player->score % g_bonus_interval)
      GiveLife();

    if (g_game.current_player->score > g_highestscore) {
      g_highestscore = g_game.current_player->score;
      PutNumber(g_highestscore, 12, 0);
    }

    PutNumber(g_game.current_player->score, 
      g_game.current_player_n == 0 ? 0 : 24, 0);
  }
}

void PutScoreboard() {
  PutText("high scores", 10, 2);

  ScoreboardEntry_t *entry;

  for (uint8_t i = 0; i < 8; i++) {
    entry = &g_scoreboard[i];

    PutNumber(entry->score, 10, 3 + i);
    PutText(entry->name, 17, 3 + i);
  }
}