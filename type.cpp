#ifndef POKEMON_TYPE_H
#define POKEMON_TYPE_H

#include <vector>
using std::vector;

enum Type {
  Normal,
  Fire,
  Water,
  Electric,
  Grass,
  Ice,
  Fighting,
  Poison,
  Ground,
  Flying,
  Psychic,
  Bug,
  Rock,
  Ghost,
  Dragon,
  Dark,
  Steel,
  Fairy
};

bool isAnyOf(Type desiredType, vector<Type> types) {
  for (Type &type : types) {
    if (type == desiredType) {
      return true;
    }
  }
  return false;
}

// Returns the effectiveness of some type on some other type. This is returned as a double - 1 being normal
// effectiveness, 2 being super effective, and 0.5 being not very effective.
//
// NOTES: To scale how multiple types work, loop over all the types of the pokemon being attacked, and update the
// modifier as you go.
double getTypeEffectiveness(Type attacking, Type defending) {
  double neutral = 1.0;
  double superEffective = 2.0;
  double notVeryEffective = 0.5;
  double noEffect = 0.0;

  switch (attacking) {
  case Normal:
    if (isAnyOf(defending, {Rock, Steel})) {
      return notVeryEffective;
    } else if (defending == Ghost) {
      return noEffect;
    }
    return neutral;
  case Fire:
    if (isAnyOf(defending, {Grass, Ice, Bug, Steel})) {
      return superEffective;
    } else if (isAnyOf(defending, {Fire, Water, Rock, Dragon})) {
      return notVeryEffective;
    }
    return neutral;
  case Water:
    if (isAnyOf(defending, {Fire, Ground, Rock})) {
      return superEffective;
    } else if (isAnyOf(defending, {Water, Grass, Dragon})) {
      return notVeryEffective;
    }
    return neutral;
  case Electric:
    if (isAnyOf(defending, {Water, Flying})) {
      return superEffective;
    } else if (isAnyOf(defending, {Electric, Grass, Dragon})) {
      return notVeryEffective;
    } else if (defending == Ground) {
      return noEffect;
    }
    return neutral;
  case Grass:
    if (isAnyOf(defending, {Water, Ground, Rock})) {
      return superEffective;
    } else if (isAnyOf(defending, {Fire, Grass, Poison, Flying, Bug, Dragon, Steel})) {
      return notVeryEffective;
    }
    return neutral;
  case Ice:
    if (isAnyOf(defending, {Grass, Ground, Flying, Dragon})) {
      return superEffective;
    } else if (isAnyOf(defending, {Fire, Water, Ice, Steel})) {
      return notVeryEffective;
    }
    return neutral;
  case Fighting:
    if (isAnyOf(defending, {Normal, Ice, Rock, Dark, Steel})) {
      return superEffective;
    } else if (isAnyOf(defending, {Poison, Flying, Psychic, Bug, Fairy})) {
      return notVeryEffective;
    } else if (defending == Ghost) {
      return noEffect;
    }
    return neutral;
  case Poison:
    if (isAnyOf(defending, {Grass, Fairy})) {
      return superEffective;
    } else if (isAnyOf(defending, {Poison, Ground, Rock, Ghost})) {
      return notVeryEffective;
    } else if (defending == Steel) {
      return noEffect;
    }
    return neutral;
  case Ground:
    if (isAnyOf(defending, {Fire, Electric, Poison, Rock, Steel})) {
      return superEffective;
    } else if (isAnyOf(defending, {Grass, Bug})) {
      return notVeryEffective;
    } else if (defending == Flying) {
      return noEffect;
    }
    return neutral;
  case Flying:
    if (isAnyOf(defending, {Grass, Fighting, Bug})) {
      return superEffective;
    } else if (isAnyOf(defending, {Electric, Rock, Steel})) {
      return notVeryEffective;
    }
    return neutral;
  case Psychic:
    if (isAnyOf(defending, {Fighting, Poison})) {
      return superEffective;
    } else if (isAnyOf(defending, {Psychic, Steel})) {
      return notVeryEffective;
    } else if (defending == Dark) {
      return noEffect;
    }
    return neutral;
  case Bug:
    if (isAnyOf(defending, {Grass, Psychic, Dark})) {
      return superEffective;
    } else if (isAnyOf(defending, {Fire, Fighting, Poison, Flying, Ghost, Steel, Fairy})) {
      return notVeryEffective;
    }
    return neutral;
  case Rock:
    if (isAnyOf(defending, {Fire, Ice, Flying, Bug})) {
      return superEffective;
    } else if (isAnyOf(defending, {Fighting, Ground, Steel})) {
      return notVeryEffective;
    }
    return neutral;
  case Ghost:
    if (isAnyOf(defending, {Psychic, Ghost})) {
      return superEffective;
    } else if (defending == Dark) {
      return notVeryEffective;
    } else if (defending == Normal) {
      return noEffect;
    }
    return neutral;
  case Dragon:
    if (defending == Dragon) {
      return superEffective;
    } else if (defending == Steel) {
      return notVeryEffective;
    } else if (defending == Fairy) {
      return noEffect;
    }
    return neutral;
  case Dark:
    if (isAnyOf(defending, {Psychic, Ghost})) {
      return superEffective;
    } else if (isAnyOf(defending, {Fighting, Dark, Fairy})) {
      return notVeryEffective;
    }
    return neutral;
  case Steel:
    if (isAnyOf(defending, {Ice, Rock, Fairy})) {
      return superEffective;
    } else if (isAnyOf(defending, {Fire, Water, Electric, Steel})) {
      return notVeryEffective;
    }
    return neutral;
  case Fairy:
    if (isAnyOf(defending, {Fighting, Dragon, Dark})) {
      return superEffective;
    } else if (isAnyOf(defending, {Fire, Poison, Steel})) {
      return notVeryEffective;
    }
  }
  return neutral;
}
#endif
