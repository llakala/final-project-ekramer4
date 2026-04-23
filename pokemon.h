#ifndef POKEMON_H
#define POKEMON_H

#include "move.h"

class Pokemon {
public:
  Pokemon(string name, int hp, int attack, int defense, int specialAttack, int specialDefense, int speed, vector<Type> types,
          vector<Move> moves) {
    this->name = name;
    this->hp = hp;
    this->attack = attack;
    this->defense = defense;
    this->specialAttack = specialAttack;
    this->specialDefense = specialDefense;
    this->speed = speed;
    this->types = types;
    this->moves = moves;
  };
  Pokemon(string name, vector<Type> types, vector<Move> moves) {
    this->hp = 100;
    this->attack = 100;
    this->defense = 100;
    this->specialAttack = 100;
    this->specialDefense = 100;
    this->speed = 100;
    this->name = name;
    this->types = types;
    this->moves = moves;
  };

  double getMoveEffectiveness(Move move, Pokemon other) {
    double multiplier = 1.0;
    Type moveType = move.getType();
    for (Type otherType : other.types) {
      multiplier *= getTypeEffectiveness(moveType, otherType);
    }
    return multiplier;
  }
private:
  string name;
  int hp;
  int attack;
  int defense;
  int specialAttack;
  int specialDefense;
  int speed;

  vector<Type> types;
  vector<Move> moves;
};
#endif
