#include "pokemon.h"
#include <iostream>
using std::cout, std::endl;

int main() {
  Move tackle = Move("Tackle", 50, type::Normal, false);
  Move voltTackle = Move("Volt Tackle", 75, type::Electric, true);

  Pokemon pikachu = Pokemon("Pikachu", {type::Electric}, {tackle, voltTackle});
  Pokemon gyarados = Pokemon("Gyarados", {type::Water, type::Flying}, {tackle});

  int hpBefore = gyarados.getHP();
  pikachu.makeMove(voltTackle, gyarados);
  int hpAfter = gyarados.getHP();

  cout << hpAfter << " / " << hpBefore << endl;
}
