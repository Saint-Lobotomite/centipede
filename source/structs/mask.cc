#include <windows.h>
#include <esat/sprite.h>
#include <stdio.h>

#include "mask.hh"

#include "../loader.hh"

void FromFile(Mask_t *mask, const char *path, Vector2_t sub_position, Vector2_t sub_size) {
	esat::SpriteHandle sprite = esat::SpriteFromFile(path);

	if (!isZero(sub_size)) {
    //printf("sub ");
    esat::SpriteHandle aux = esat::SubSprite(sprite, 
      sub_position.x, sub_position.y, 
      sub_size.x, sub_size.y
    );

    esat::SpriteRelease(sprite);

    sprite = aux;
  }

	uint8_t RGBA[4] = {0};

	int mx = esat::SpriteWidth(sprite);
	int my = esat::SpriteHeight(sprite);

	if (mx*my > kMask_WordCount*4) {
    printf("FromFile: %s es demasiado grande (%d x %d)", path, mx, my);
  }

	//printf("%d, %d\n", mx, my);

  mask->size = {mx, my};

	for (int y = 0; y < my; y++) {
    for (int x = 0; x < mx; x++) {

      esat::SpriteGetPixel(sprite, x,y, RGBA);

      if (RGBA[3] == 255) { // El pixel es opaco
        if (RGBA[0] >= 200) { // Rojo o veige

          if (RGBA[1] >= 200) { // Veige
            WritePair(mask, x,y, 1);
          } else {
            WritePair(mask, x,y, 2);
          }

        } else { // Verde
          WritePair(mask, x,y, 3);
        }
      }

    }
  }

	esat::SpriteRelease(sprite);
}


int GetIndex(Mask_t *mask, int x, int y) {
    return y * mask->size.x + x;
}

bool IsValidPosition(Mask_t *mask, int x, int y) {
    return x >= 0 && y >= 0
        && x < mask->size.x && y < mask->size.y 
        && GetIndex(mask, x, y) / 4 < kMask_WordCount;
}


uint8_t ReadPair(uint8_t word, uint8_t i) {
    return (word >> (i*2)) & 3;
}

void WritePair(uint8_t *word, uint8_t i, uint8_t v) {
	uint8_t shift = i * 2;
  
  *word = 
  (*word & ~(3 << shift)) // Limpiar
  | ((v & 3) << shift); // Set
}


uint8_t ReadPair(Mask_t *mask, int x, int y) {
    uint8_t i = GetIndex(mask, x, y);

    return ReadPair(
      mask->matrix[i / 4], 
      i % 4
    );
}

void WritePair(Mask_t *mask, int x, int y, uint8_t v) {
    uint8_t i = GetIndex(mask, x, y);

    WritePair(
      &mask->matrix[i / 4], 
      i % 4, 
      v
    );
}