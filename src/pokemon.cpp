#include "pokemon.h"
#include "type.h"
#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
using std::endl, std::ifstream, std::stringstream, std::left;
using std::to_string;

Pokemon::Pokemon(string name, vector<Type> types, vector<Move> moves) : name(name), types(types), moves(moves) {};
Pokemon::Pokemon(string filename) {
  ifstream file(filename);
  char newline = '\n';
  if (!file.good()) {
    string error = "Input file '" + filename + "' doesn't exist.\nPlease pass a valid filename and try again.";
    throw std::runtime_error(error);
  }

  getline(file, name);

  int numTypes;
  string typeName;
  file >> numTypes;
  file.get(); // Consume newline
  for (int i = 0; i < numTypes; i++) {
    getline(file, typeName);
    types.push_back(type::createType(typeName));
  }

  int numMoves;
  string moveName;
  int movePower;
  string moveTypeName;
  type::Type moveType;
  bool isSpecial;
  file >> numMoves;
  file.get(); // Consume newline
  for (int i = 0; i < numMoves; i++) {
    getline(file, moveName);
    getline(file, moveTypeName);
    moveType = type::createType(moveTypeName);
    file >> movePower;
    file >> isSpecial;
    file.get(); // consume newline
    moves.push_back(Move(moveName, moveType, movePower, isSpecial));
  }

  file >> totalHP;
  currentHP = totalHP;
  file >> attack;
  file >> defense;
  file >> specialAttack;
  file >> specialDefense;
  file >> speed;

  file.close();
};

int Pokemon::getCurrentHP() {
  return currentHP;
}

int Pokemon::getTotalHP() {
  return totalHP;
}

string Pokemon::getName() {
  return name;
}

vector<Move> Pokemon::getMoves() {
  return moves;
}

bool Pokemon::takeDamage(int damage) {
  currentHP = std::max(0, currentHP - damage);
  return currentHP == 0;
}

bool Pokemon::makeMove(Move move, Pokemon &target, int &damage) {
  // Calculate type effectiveness bonus
  Type moveType = move.getType();
  double typeMultiplier = 1.0;
  for (Type otherType : target.types) {
    typeMultiplier *= type::getEffectiveness(moveType, otherType);
  }

  // Calculate stab bonus
  double stabMultiplier = 1.0;
  if (type::isAnyOf(move.getType(), target.types)) {
    stabMultiplier = 1.5;
  }

  int relevantAttack;
  int relevantDefense;
  if (move.isSpecial()) {
    relevantAttack = this->specialAttack;
    relevantDefense = target.specialDefense;
  } else {
    relevantAttack = this->attack;
    relevantDefense = target.defense;
  }

  damage = 2 * level;
  damage = damage / 5 + 2;
  damage = damage * move.getPower() * attack / defense;
  damage = damage / 50 + 2;
  damage = damage * stabMultiplier * typeMultiplier;

  return target.takeDamage(int(damage));
}

template <typename T>
concept Streamable = requires(std::ostream os, T value) {
  { os << value };
};

void printField(ostream &outs, string key, Streamable auto value) {
  int keyWidth = 17;
  outs << left << std::setw(keyWidth) << key << value << endl;
}

ostream &operator<<(ostream &outs, const Pokemon &pokemon) {
  printField(outs, "Name", pokemon.name);

  string types;
  for (int i = 0; i < pokemon.types.size(); i++) {
    if (i != 0) {
      types = types + " / ";
    }
    types = types + type::typeToString(pokemon.types[i]);
  }

  printField(outs, "HP", to_string(pokemon.currentHP) + "/" + to_string(pokemon.totalHP));
  printField(outs, "Type", types);
  printField(outs, "Attack", pokemon.attack);
  printField(outs, "Defense", pokemon.defense);
  printField(outs, "Special Attack", pokemon.specialAttack);
  printField(outs, "Special Defense", pokemon.specialDefense);
  printField(outs, "Speed", pokemon.speed);

  int numMoves = pokemon.moves.size();
  for (int i = 0; i < numMoves; i++) {
    Move move = pokemon.moves[i];
    printField(outs, "Move " + to_string(i + 1), move.getName());
  }
  return outs;
}
