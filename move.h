#ifndef POKEMON_MOVE_H
#define POKEMON_MOVE_H

#include "type.h"
#include <vector>

class Move {
  int attackPower;

  int numTypes;
  Type type;
};
#endif
