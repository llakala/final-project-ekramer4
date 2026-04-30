#include "type.h"
#include <stdexcept>

string type::typeToString(Type type) {
  switch (type) {
  case Normal:
    return "Normal";
  case Fire:
    return "Fire";
  case Water:
    return "Water";
  case Electric:
    return "Electric";
  case Grass:
    return "Grass";
  case Ice:
    return "Ice";
  case Fighting:
    return "Fighting";
  case Poison:
    return "Poison";
  case Ground:
    return "Ground";
  case Flying:
    return "Flying";
  case Psychic:
    return "Psychic";
  case Bug:
    return "Bug";
  case Rock:
    return "Rock";
  case Ghost:
    return "Ghost";
  case Dragon:
    return "Dragon";
  case Dark:
    return "Dark";
  case Steel:
    return "Steel";
  case Fairy:
    return "Fairy";
  }
  return "Impossible case";
}

type::Type type::createType(string typeName) {
  if (typeName == "Normal") {
    return Normal;
  } else if (typeName == "Fire") {
    return Fire;
  } else if (typeName == "Water") {
    return Water;
  } else if (typeName == "Electric") {
    return Electric;
  } else if (typeName == "Grass") {
    return Grass;
  } else if (typeName == "Ice") {
    return Ice;
  } else if (typeName == "Fighting") {
    return Fighting;
  } else if (typeName == "Poison") {
    return Poison;
  } else if (typeName == "Ground") {
    return Ground;
  } else if (typeName == "Flying") {
    return Flying;
  } else if (typeName == "Psychic") {
    return Psychic;
  } else if (typeName == "Bug") {
    return Bug;
  } else if (typeName == "Rock") {
    return Rock;
  } else if (typeName == "Ghost") {
    return Ghost;
  } else if (typeName == "Dragon") {
    return Dragon;
  } else if (typeName == "Dark") {
    return Dark;
  } else if (typeName == "Steel") {
    return Steel;
  } else if (typeName == "Fairy") {
    return Fairy;
  } else {
    string error = "Type name '" + typeName + "' wasn't a valid type.";
    throw std::runtime_error(error);
  }
}

bool type::isAnyOf(type::Type desiredType, vector<Type> types) {
  for (Type &type : types) {
    if (type == desiredType) {
      return true;
    }
  }
  return false;
}

// Returns the effectiveness of some type on some other type. This is returned as a double - 1 being normal
// effectiveness, 2 being super effective, and 0.5 being not very effective.
double type::getEffectiveness(Type attacking, Type defending) {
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
