#include <iostream>
using std::cout;
using std::endl;

#include "pokemon.h"

int main() {
  Move tackle = Move("Tackle", 50, Normal);
  Move voltTackle = Move("Volt Tackle", 75, Electric);
  Pokemon pikachu = Pokemon("Pikachu", {Electric}, {tackle, voltTackle });
  Pokemon gyarados = Pokemon("Gyarados", {Water, Flying}, {tackle});

  cout << pikachu.getMoveEffectiveness(voltTackle, gyarados) << endl;
}
