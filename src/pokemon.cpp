#include "pokemon.h"
#include <fstream>
using std::endl, std::ifstream, std::stringstream;

Pokemon::Pokemon(string name, vector<Type> types, vector<Move> moves)
    : name(name), types(types), moves(moves) {};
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
  for(int i = 0; i < numTypes; i++) {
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
  for(int i = 0; i < numMoves; i++) {
    getline(file, moveName);
    getline(file, moveTypeName);
    moveType = type::createType(moveTypeName);
    file >> movePower;
    file >> isSpecial;
    file.get(); // consume newline
    moves.push_back(Move(moveName, moveType, movePower, isSpecial));
  }

  file >> level;
  file >> hp;
  file >> attack;
  file >> defense;
  file >> specialAttack;
  file >> specialDefense;
  file >> speed;

  file.close();
};

ostream &operator<<(ostream &outs, const Pokemon &pokemon) {
  outs << "Name: " << pokemon.name << endl;
  outs << "Level: " << pokemon.level << endl;
  outs << "Type:";
  for (Type type : pokemon.types) {
    outs << " " << type::typeToString(type);
  }
  outs << endl << endl;
  outs << "HP: " << pokemon.hp << endl;
  outs << "Attack: " << pokemon.attack << endl;
  outs << "Defense: " << pokemon.defense << endl;
  outs << "Special Attack: " << pokemon.specialAttack << endl;
  outs << "Special Defense: " << pokemon.specialDefense << endl;
  outs << "Speed: " << pokemon.speed << endl;
  for (int i = 0; i < pokemon.moves.size(); i++) {
    outs << endl;
    outs << "Move " << i+1 << ":" << endl;
    outs << pokemon.moves[i];
  }
  return outs;
}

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
