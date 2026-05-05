#ifndef POKEMON_H
#define POKEMON_H

#include "move.h"

class Pokemon {
public:
  Pokemon(string name, vector<Type> types, vector<Move> moves);
  Pokemon(string filepath);

  int getCurrentHP();
  int getTotalHP();
  string getName();
  vector<Move> getMoves();
  bool makeMove(Move move, Pokemon &target, int &damage);
  friend ostream &operator<<(ostream &outs, const Pokemon &pokemon);

private:
  int currentHP;
  int totalHP;
  int attack;
  int defense;
  int specialAttack;
  int specialDefense;
  int speed;
  int level = 50;

  string name;
  vector<Type> types;
  vector<Move> moves;

  bool takeDamage(int damage);
};
#endif
