#ifndef POKEMON_H
#define POKEMON_H

#include "move.h"

class Pokemon {
public:
  Pokemon(string name, vector<Type> types, vector<Move> moves);
  Pokemon(string filepath);

  int getHP();
  void makeMove(Move move, Pokemon &other);
  friend ostream &operator<<(ostream &outs, const Pokemon &pokemon);

private:
  // Constants for now
  int hp = 100;
  int attack = 100;
  int defense = 100;
  int specialAttack = 100;
  int specialDefense = 100;
  int speed = 100;
  int level = 50;

  string name;
  vector<Type> types;
  vector<Move> moves;

  void takeDamage(int damage);
};
#endif
