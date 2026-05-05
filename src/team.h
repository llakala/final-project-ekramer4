#include "pokemon.h"

const string teamsDirectory = "../teams/";
class Team {
public:
  Team(string playerName);

  string getPlayerName();
  Pokemon &getCurrentPokemon();
  ostream &displayMoves(ostream &outs);
  bool makeMove(string moveName, Pokemon &target, int &damage);
  void swap(string newPokemon);
  int getNumPokemon();
  static vector<string> getValidTeams();

  void operator()(string inputtedTeam);
  friend ostream &operator<<(ostream &outs, const Team &team);

private:
  string playerName;
  vector<Pokemon> teamMembers;
  bool is_created;

  void checkForOtherTeamMembers() const;
};
