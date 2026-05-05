#include "team.h"
#include "pokemon.h"
#include <filesystem>
#include <stdexcept>
#include <vector>

using std::endl;
using std::ifstream;
using std::runtime_error;
using std::to_string;
using std::filesystem::directory_entry;
using std::filesystem::directory_iterator;
using std::filesystem::exists;
using std::filesystem::is_directory;
using std::filesystem::is_empty;

Team::Team(string playerName) : playerName(playerName) {}

string Team::getPlayerName() {
  return this->playerName;
};

int Team::getNumPokemon() {
  return teamMembers.size();
};

Pokemon &Team::getCurrentPokemon() {
  if (teamMembers.size() == 0) {
    string err = "No alive team members left to select";
    throw std::runtime_error(err);
  }
  if (teamMembers[0].getCurrentHP() == 0) {
    teamMembers.erase(teamMembers.begin());
  }
  return teamMembers[0];
}

void Team::checkForOtherTeamMembers() const {
  if (teamMembers.size() == 0) {
    string err = "Team is empty - can't print team members";
    throw std::runtime_error(err);
  } else if (teamMembers.size() == 1) {
    string err = "Team only has one pokemon remaining - can't print other team members";
    throw std::runtime_error(err);
  }
}

vector<string> Team::getValidTeams() {
  vector<string> teams;
  for (directory_entry file : directory_iterator(teamsDirectory)) {
    string teamName = file.path().filename().string();
    teams.push_back(teamName);
  }
  return teams;
}

ostream &Team::displayMoves(ostream &outs) {
  Pokemon current = getCurrentPokemon();
  for (Move move : current.getMoves()) {
    outs << move << endl;
  }
  return outs;
}

void makeLowercase(string &str) {
  for (auto &ch : str) {
    ch = tolower(ch);
  }
}

bool Team::makeMove(string inputtedMove, Pokemon &target, int &damage) {
  Pokemon currentPokemon = getCurrentPokemon();
  vector<Move> moves = currentPokemon.getMoves();

  string currentMoveName;
  makeLowercase(inputtedMove);

  bool foundMove = false;
  Move move = moves[0];
  for (int i = 0; i < moves.size(); i++) {
    currentMoveName = moves[i].getName();
    makeLowercase(currentMoveName);
    if (currentMoveName == inputtedMove) {
      foundMove = true;
      break;
    }
  }
  if (!foundMove) {
    string err = "No move with name " + inputtedMove + " found";
    throw runtime_error(err);
  }

  return currentPokemon.makeMove(move, target, damage);
}

void Team::swap(string inputtedName) {
  string currentPokemonName = getCurrentPokemon().getName();
  makeLowercase(currentPokemonName);
  makeLowercase(inputtedName);

  string err;
  if (inputtedName == currentPokemonName) {
    err = "Can't swap to the currently selected pokemon!";
    throw std::runtime_error(err);
  }

  bool foundName = false;
  checkForOtherTeamMembers(); // throw if no other members exist
  for (int i = 1; i < teamMembers.size(); i++) {
    currentPokemonName = teamMembers[i].getName();
    makeLowercase(currentPokemonName);
    if (inputtedName == currentPokemonName) {
      foundName = true;
      std::swap(teamMembers[0], teamMembers[i]);
    }
  }
  if (!foundName) {
    err = "No pokemon with name " + inputtedName + " found";
    throw runtime_error(err);
  }
}

void Team::operator()(string inputtedTeam) {
  string teamPath = teamsDirectory + inputtedTeam;

  string error;
  if (!exists(teamPath)) {
    error = "Team " + inputtedTeam + " doesn't exist on the filesystem.";
    throw runtime_error(error);
  }
  if (!is_directory(teamPath)) {
    error = "Team " + inputtedTeam + " existed, but wasn't a folder.";
    throw runtime_error(error);
  }
  if (is_empty(teamPath)) {
    error = "Team " + inputtedTeam + " was empty. Please provide some team members!";
    throw runtime_error(error);
  }

  int pokemonIndex = 0;
  int fileCount = 0;
  for (directory_entry file : directory_iterator(teamPath)) {
    fileCount++;
  }
  string filepath;
  for (int i = 1; i <= fileCount; i++) {
    filepath = teamPath + "/" + to_string(i) + ".data";
    teamMembers.push_back(Pokemon(filepath));
  }
}

ostream &operator<<(ostream &outs, const Team &team) {
  team.checkForOtherTeamMembers(); // throw if no other members exist
  for (int i = 1; i < team.teamMembers.size(); i++) {
    if (i != 1) {
      outs << endl;
    }
    outs << team.teamMembers[i];
  }
  return outs;
};
