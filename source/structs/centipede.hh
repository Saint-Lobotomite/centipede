#ifndef CENTIPEDE_HH
#define CENTIPEDE_HH

#include "body.hh"

struct Centipede_t {
  bool active = false;
  uint8_t speed = false;

  bool dying = false;
  bool poisoned = false;

  char hdir = 1;
  char vdir = 1;
  
  unsigned int lifetime = 0;

  Centipede_t *heading; // La parte de adelante
  Centipede_t *tailing; // La parte de atras

  Body_t body = {};
};


const uint8_t kCentipede_registry_capacity = 12;
extern Centipede_t kCentipede_registry[kCentipede_registry_capacity];

void Construct(Centipede_t **self); // preguntar a fede si podemos hacer una funcion que pase una referencia
void Destruct(Centipede_t *self);

void Dead(Centipede_t *self);

void UpdateTrack(Centipede_t *self);
void UpdateSpeed(Centipede_t *self);

// Hace que other sea la cabeza de self, actualizando propiedades
void LinkTo(Centipede_t *self, Centipede_t *other);

void Tick(Centipede_t *self);


bool IsEdgeAhead(Centipede_t *self);

bool IsMushroomAhead(Centipede_t *self);

bool IsCreatureAhead(Centipede_t *self);


void ClearCentipedes();

// Crea el ciempies de la ronda indicada (0 = primera)
// Calcula la longitud, las cabezas sueltas y la velocidad segun la ronda
void SpreadCentipedes(uint8_t rounds = 0);

extern int g_centipede_spawner_tick; // Spawner de cabezas cuando una llega al limite
extern uint8_t g_centipede_spawner_c;

#endif // CENTIPEDE_HH