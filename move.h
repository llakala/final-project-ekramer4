#ifndef POKEMON_MOVE_H
#define POKEMON_MOVE_H

#include "type.cpp"
#include <string>
using std::string;


class Move {
public:
  Move(string moveName, int moveAttack, Type moveType)
      : name(moveName), attackPower(moveAttack), type(moveType) {}
  Type getType() {
    return type;
  }

private:
  string name;
  int attackPower;
  Type type;
};
#endif
