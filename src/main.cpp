#include "pokemon.h"
#include <iostream>
using std::cout, std::endl;

int main() {
  Move tackle = Move("Tackle", 50, type::Normal);
  Move voltTackle = Move("Volt Tackle", 75, type::Electric);
  Pokemon pikachu = Pokemon("Pikachu", {type::Electric}, {tackle, voltTackle});
  Pokemon gyarados = Pokemon("Gyarados", {type::Water, type::Flying}, {tackle});

  cout << pikachu.getMoveEffectiveness(voltTackle, gyarados) << endl;
}
