#ifndef SCREEN_TEXT_HH
#define SCREEN_TEXT_HH

#include "cirno.hh"

void PutChar(char c, uint8_t x, uint8_t y);


void PutText(const char *txt, uint8_t x, uint8_t y);

void PutNumber(unsigned int n, uint8_t x, uint8_t y);

void PutTinyNumber(uint8_t n, uint8_t x, uint8_t y);


#endif // SCREEN_TEXT_HH