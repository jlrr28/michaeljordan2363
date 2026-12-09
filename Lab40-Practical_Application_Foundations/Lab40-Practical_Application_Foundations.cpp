#include <string>

#include<list>
#include<map>
#include<set>
#include<vector>
#include<array>

#include <iostream>
#include <fstream>
using namespace std;

//Choosing to name some of my variables to mirror the way stats are usually displayed,
//rather than name them based on normal coding convention, hope you are good with that
struct Game {
	string oppTeam;
	bool playedInGame;
	int MIN;
	int PTS;
	int madeFG;
	int attemptFG;
	int made3PTS;
	int attempt3PTS;
	int madeFT;
	int attemptFT;
	int REB;
	int AST;
	int STL;
	int BLK;
	int TO;
	int PF;
	
	Game() { oppTeam = "N/A"; playedInGame = 0; MIN = 0; PTS = 0; madeFG = 0; 
	attemptFG = 0; made3PTS = 0; attempt3PTS;
	}
};

class Player {
private:
	array<string, 2> team;
	string name;
	int age;
	int playerNum;
	vector<Game> Games;

public:
	Player() { team = { "NOT", "No Team" }; name = "Nobody"; age = 999; playerNum = 100; }

	void insertGame(Game g) { Games.push_back(g); }

	void print() {
		cout << team[0] << " " << name << " age " << age << " #" << playerNum << endl;



	}

};

int main()
{
	Player player1;
	player1.print();
	Game game1;
	

}

