#ifndef TRACK_HH
#define TRACK_HH

#include "mask.hh"

struct Track_t {
  uint8_t length = 0;

  Mask_t frame[38] = {0};
};

Mask_t* GetMask(Track_t *self);

#endif // TRACK_HH