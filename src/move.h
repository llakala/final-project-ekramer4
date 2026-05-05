#ifndef POKEMON_MOVE_H
#define POKEMON_MOVE_H

#include "type.h"
#include <string>
using type::Type, std::string, std::ostream;

class Move {
public:
  Move(string name, Type type, int power, bool special);
  string getName() const;
  Type getType();
  int getPower();
  bool isSpecial();
  friend ostream &operator<<(ostream &outs, const Move &move);

private:
  string name;
  int power;
  Type type;
  bool special;
};
#endif
