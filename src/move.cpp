#include "move.h"

Move::Move(string name, int power, Type type, bool special)
    : name(name), power(power), type(type), special(special) {}

int Move::getPower() {
  return power;
}
Type Move::getType() {
  return type;
}
string Move::getName() {
  return name;
}
bool Move::isSpecial() {
  return special;
}
