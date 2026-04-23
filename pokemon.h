#ifndef POKEMON_H
#define POKEMON_H

#include "type.h"
#include "move.h"
#include <vector>

class Pokemon {
  int hp;
  int attack;
  int defense;
  int specialAttack;
  int specialDefense;
  int speed;

  std::vector<Type> types;
  std::vector<Move> moves;
};
#endif
