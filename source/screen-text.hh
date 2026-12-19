#ifndef SCREEN_TEXT_HH
#define SCREEN_TEXT_HH

#include "cirno.hh"

char InitialInputMap(char n);

void PutChar(char c, uint8_t x, uint8_t y, bool force = false);


void PutText(const char *txt, uint8_t x, uint8_t y, bool force = false);

void PutNumber(uint32_t n, uint8_t x, uint8_t y, bool force = false);

void PutTinyNumber(uint8_t n, uint8_t x, uint8_t y, bool force = false);


#endif // SCREEN_TEXT_HH