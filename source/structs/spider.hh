#ifndef SPIDER_HH
#define SPIDER_HH

#include "body.hh"

struct Spider_t {
  bool active = false;

  bool dying = false;

  uint32_t lifetime = 0;
  uint8_t next_decision = 0;

  uint8_t speed = 1;

  char o_hdir = 0; // original
  char hdir = 0;
  char vdir = 1;

  Body_t body = {};
}
 
extern Spider_t kSpider_registry;

void Construct(Spider_t **self);
void Destruct(Spider_t *self);

void Dead(Spider_t *self);

void Tick(Spider_t *self);

#endif // SPIDER_HH