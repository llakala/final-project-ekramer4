#include "move.h"

Move::Move(string moveName, int moveAttack, Type moveType) : name(moveName), attackPower(moveAttack), type(moveType) {}
Type Move::getType() {
  return type;
}
