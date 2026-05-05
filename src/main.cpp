#include "team.h"
#include <algorithm>
#include <iostream>
#include <string>
using std::cin, std::cout, std::endl;
using std::runtime_error;

void printTeamOptions(vector<string> selectedTeams) {
  vector<string> validTeams = Team::getValidTeams();
  for (string team : selectedTeams) {
    validTeams.erase(std::remove(validTeams.begin(), validTeams.end(), team), validTeams.end());
  }
  cout << "Your team options are: ";
  for (int i = 0; i < validTeams.size(); i++) {
    if (i == 0) {
      cout << validTeams[i];
    } else {
      cout << ", " << validTeams[i];
    }
  }
  cout << endl;
}

void clearScreen() {
  int status = system("clear"); // Ignore result
}

string selectTeam(Team &team, vector<string> &filteredTeams) {
  string playerName = team.getPlayerName();
  string chosenTeam;
  bool selected = false;

  cout << endl;
  while (!selected) {
    printTeamOptions(filteredTeams);
    cout << "Please select a valid team for " << playerName << ": ";
    getline(cin, chosenTeam);
    try {
      team(chosenTeam);
      cout << playerName << " selected team " << chosenTeam << endl;
      filteredTeams.push_back(chosenTeam);
      selected = true;
    } catch (runtime_error err) {
      cout << endl << err.what() << endl;
    }
  }
  return chosenTeam;
}

bool turn(Team &player, Team &enemy) {
  string playerName = player.getPlayerName();
  string currentAction;

  cout << "--------------------------------------------------" << endl;
  cout << "Hello, " << playerName << endl << endl;
  cout << "Your current pokemon is: " << endl << player.getCurrentPokemon() << endl;

  bool done = false;
  while (!done) {
    cout << "Your actions are: m (move), p (change pokemon), s (status)" << endl;
    cout << "Please select an action: ";
    getline(cin, currentAction);
    cout << endl;
    if (currentAction == "m") {
      cout << "Your move options are:" << endl;
      player.displayMoves(cout);
      bool selectedMove = false;
      string moveName;
      while (!selectedMove) {
        cout << endl << "Please type the name of the move to use: ";
        getline(cin, moveName);
        Pokemon &enemyTarget = enemy.getCurrentPokemon();

        try {
          int damage;
          string targetName = enemyTarget.getName();
          bool fainted = player.makeMove(moveName, enemyTarget, damage);
          cout << "Target " << targetName << " took " << damage << " damage!" << endl;
          if (fainted) {
            cout << "Target " << targetName << " took " << damage << " damage!" << endl;
            if (enemy.getNumPokemon() == 1) {
              return true;
            }
          }
          selectedMove = true;
        } catch (std::runtime_error err) {
          cout << err.what() << endl;
        }
      }
      done = true;
    } else if (currentAction == "p") {
      cout << "Your options for pokemon to swap to are:" << endl;
      cout << player;

      bool selectedPokemon = false;
      string pokemonName;
      string currentPokemonName = player.getCurrentPokemon().getName();
      while (!selectedPokemon) {
        cout << endl << "Please type the name of the pokemon you would like to swap to: ";
        getline(cin, pokemonName);
        try {
          player.swap(pokemonName);
          cout << player.getPlayerName() << " sent out " << player.getCurrentPokemon().getName() << "!" << endl;
          selectedPokemon = true;
        } catch (std::runtime_error err) {
          cout << err.what() << endl;
        }
      }
      done = true;
    } else if (currentAction == "s") {
      cout << "Your current pokemon is: " << endl << player.getCurrentPokemon() << endl;
    } else {
      cout << "Invalid action selected.";
    }
  }
  return false;
}

int main() {
  Team player("Player 1");
  Team enemy("Player 2");
  vector<string> filteredTeams;

  // clearScreen();
  cout << "Welcome to the Pokemon battle simulator!" << endl;
  filteredTeams.push_back(selectTeam(player, filteredTeams));
  selectTeam(enemy, filteredTeams);
  cout << endl;

  cout << player.getPlayerName() << " sent out " << player.getCurrentPokemon().getName() << "!" << endl;
  cout << enemy.getPlayerName() << " sent out " << enemy.getCurrentPokemon().getName() << "!" << endl;

  // clearScreen();
  bool over = false;
  while (!over) {
    if (turn(player, enemy)) {
      cout << player.getPlayerName() << " won!!!" << endl;
    }
    std::swap(player, enemy);
  }
}
