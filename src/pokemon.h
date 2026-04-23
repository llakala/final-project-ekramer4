#ifndef POKEMON_H
#define POKEMON_H

#include "move.h"

class Pokemon {
public:
  Pokemon(string name, int hp, int attack, int defense, int specialAttack, int specialDefense, int speed,
          vector<Type> types, vector<Move> moves);
  Pokemon(string name, vector<Type> types, vector<Move> moves);

  double getMoveEffectiveness(Move move, Pokemon other);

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
