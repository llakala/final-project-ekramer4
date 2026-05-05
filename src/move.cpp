#include "move.h"
#include <ostream>
using std::endl;

Move::Move(string name, Type type, int power, bool special)
    : name(name), type(type), power(power), special(special) {}

ostream &operator<<(ostream &outs, const Move &move) {
  outs << "Name: " << move.name << endl;
  outs << "Type: " << type::typeToString(move.type) << endl;
  outs << "Power: " << move.power << endl;
  outs << "Special: " << (move.special ? "true" : "false") << endl;
  return outs;
}

int Move::getPower() {
  return power;
}
Type Move::getType() {
  return type;
}
string Move::getName() const {
  return name;
}
bool Move::isSpecial() {
  return special;
}
