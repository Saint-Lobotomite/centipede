#include "screen-text.hh"

#include <stdio.h>

#include "loader.hh"
#include "structs/mushroom.hh"

char GetCharIndex(char c) {
  if (c == 'C') return 36;
  if (c == 'P') return 37;
  if ('0' <= c && c <= '9') return c - '0';         // 0-9 -> 0-9
  if ('a' <= c && c <= 'z') return 10 + (c - 'a');  // a-z -> 10-35

  return -1; // No existe
}

// 0-25: a-z | 26-35: 0-9 | otro: espacio
char InitialInputMap(char n) {
  if (0 <= n && n <= 25)
    return 'a' + n;
  else {
    if (26 <= n && n <= 35) {
      n -= 26;
      return '0' + n;
    } else {
      return ' ';
    }
  }
}

void PutChar(char c, uint8_t x, uint8_t y, bool force) {
  c = GetCharIndex(c);
  if ((c > -1 || force) && IsValidMushroom(x, y)) {
    Mushroom_t *mush = &kMushroom_registry[x][y];
    
    Destruct(mush);

    mush->active = true;
    mush->health = 5;

    mush->body.position = { x*8, y*8 };

    if (c == -1) {
      mush->active = false;
    } else {
      mush->body.track = g_assets.text;
      mush->body.track_tick = c;
    }
  }
}


void PutText(const char *txt, uint8_t x, uint8_t y, bool force) {
  for (uint8_t i = 0; txt[i] != '\0'; i++) {
    PutChar(txt[i], x+i, y, force);
  }
}

void PutNumber(uint32_t n, uint8_t x, uint8_t y, bool force) {
  n = clamp(n, 0, 999999);
  
  char txt[7] = {0};
  sprintf(txt, "%06d", n);

  for (uint8_t i = 0; i < 4; i++) {
    if (txt[i] == '0') txt[i] = ' ';
    else i = 4;
  }

  PutText(&txt[0], x, y, force);
}

void PutTinyNumber(uint8_t n, uint8_t x, uint8_t y, bool force) {
  n = clamp(n, 0, 99);

  char txt[3] = {'0', '0', 0};
  
  sprintf(txt, "%02d", n);

  PutText(&txt[0], x, y, force);
}