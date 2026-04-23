#include "pokemon.h"
#include "type.h"
#include <algorithm>

Pokemon::Pokemon(string name, vector<Type> types, vector<Move> moves) : name(name), types(types), moves(moves) {};

void Pokemon::takeDamage(int damage) {
  hp = std::max(0, hp - damage);
}

int Pokemon::getHP() {
  return hp;
}

void Pokemon::makeMove(Move move, Pokemon &other) {
  // Calculate type effectiveness bonus
  Type moveType = move.getType();
  double typeMultiplier = 1.0;
  for (Type otherType : other.types) {
    typeMultiplier *= type::getEffectiveness(moveType, otherType);
  }

  // Calculate stab bonus
  double stabMultiplier = 1.0;
  if (type::isAnyOf(move.getType(), other.types)) {
    stabMultiplier = 1.5;
  }

  int relevantAttack;
  int relevantDefense;
  if (move.isSpecial()) {
    relevantAttack = this->specialAttack;
    relevantDefense = other.specialDefense;
  } else {
    relevantAttack = this->attack;
    relevantDefense = other.defense;
  }

  double damage = 2 * level;
  damage = damage / 5 + 2;
  damage = damage * move.getPower() * attack / defense;
  damage = damage / 50 + 2;
  damage = damage * stabMultiplier * typeMultiplier;

  other.takeDamage(int(damage));
}
