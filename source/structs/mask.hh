#ifndef MASK_HH
#define MASK_HH 1

#include "../cirno.hh"

const uint8_t kMask_WordCount = 32;

struct Mask_t {
    Vector2_t size;

    uint8_t matrix[kMask_WordCount] = {0};
};

void FromFile(Mask_t *mask, const char *path, 
  Vector2_t sub_position = {0,0},
  Vector2_t sub_size = {0,0}
);

int GetIndex(Mask_t *mask, int x, int y);
bool IsValidPosition(Mask_t *mask, int x, int y);

uint8_t ReadPair(uint8_t word, uint8_t i);
void WritePair(uint8_t *word, uint8_t i, uint8_t v);

uint8_t ReadPair(Mask_t *mask, int x, int y);
void WritePair(Mask_t *mask, int x, int y, uint8_t v);

#endif // MASK_HH