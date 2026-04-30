#include "pokemon.h"
#include <iostream>
using std::cout, std::endl;

int main() {
  Move tackle = Move("Tackle", type::Normal, 50, false);
  Move voltTackle = Move("Volt Tackle", type::Electric, 75, true);

  Pokemon pikachu = Pokemon("../data/pikachu.data");
  cout << pikachu << endl;

  // Pokemon gyarados = Pokemon("Gyarados", {type::Water, type::Flying}, {tackle});
  //
  // int hpBefore = gyarados.getHP();
  // pikachu.makeMove(tackle, gyarados);
  // int hpAfter = gyarados.getHP();
  //
  // cout << hpAfter << " / " << hpBefore << endl;
}
