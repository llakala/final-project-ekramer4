#ifndef POKEMON_MOVE_H
#define POKEMON_MOVE_H

#include "type.h"
#include <string>
using type::Type, std::string;

class Move {
public:
  Move(string name, int power, Type type, bool special);
  string getName();
  int getPower();
  Type getType();
  bool isSpecial();

private:
  string name;
  int power;
  Type type;
  bool special;
};
#endif
