#ifndef POKEMON_TYPE_H
#define POKEMON_TYPE_H

#include <string>
#include <vector>
using std::vector, std::string;

namespace type {

enum Type {
  Normal,
  Fire,
  Water,
  Electric,
  Grass,
  Ice,
  Fighting,
  Poison,
  Ground,
  Flying,
  Psychic,
  Bug,
  Rock,
  Ghost,
  Dragon,
  Dark,
  Steel,
  Fairy
};

Type createType(string typeName);
string typeToString(Type type);

bool isAnyOf(Type desiredType, vector<Type> types);

// Returns the effectiveness of some type on some other type. This is returned as a double - 1 being normal
// effectiveness, 2 being super effective, and 0.5 being not very effective.
//
// NOTES: To scale how multiple types work, loop over all the types of the pokemon being attacked, and update the
// modifier as you go.
double getEffectiveness(Type attacking, Type defending);
} // namespace type

#endif
