#ifndef POKEMON_MOVE_H
#define POKEMON_MOVE_H

#include "type.h"
#include <string>
using type::Type, std::string;

class Move {
public:
  Move(string moveName, int moveAttack, Type moveType);
  Type getType();

private:
  string name;
  int attackPower;
  Type type;
};
#endif
