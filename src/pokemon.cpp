#include "pokemon.h"

Pokemon::Pokemon(string name, int hp, int atk, int def, int spA, int spD, int speed,
                 vector<Type> types, vector<Move> moves)
    : hp(hp), attack(atk), defense(def), specialAttack(spA), specialDefense(spD), speed(speed),
    name(name), types(types), moves(moves) {};

Pokemon::Pokemon(string name, vector<Type> types, vector<Move> moves)
    : hp(100), attack(100), defense(100), specialAttack(100), specialDefense(100), speed(100),
    name(name), types(types), moves(moves) {};

double Pokemon::getMoveEffectiveness(Move move, Pokemon other) {
  double multiplier = 1.0;
  Type moveType = move.getType();
  for (Type otherType : other.types) {
    multiplier *= getTypeEffectiveness(moveType, otherType);
  }
  return multiplier;
}
