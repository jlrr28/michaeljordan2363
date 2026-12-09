#include <string>

#include<list>
#include<map>
#include<set>
#include<vector>
#include<array>

#include <iostream>
#include <fstream>
using namespace std;

const int GAMESMEASURED = 1;

//Choosing to name some of my variables to mirror the way stats are traditionally displayed,
//rather than name them based on normal coding convention, hope you are good with that
struct Game {
	bool winLoss;
	string oppTeam;
	bool playedInGame;
	int MIN;
	int PTS;
	int madeFGoal;
	int attemptFGoal;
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
	//Doing 999 instead of 0 to make it more obovious something went wrong
	Game() {winLoss = 0; oppTeam = "N/A"; playedInGame = 0; MIN = 999; PTS = 999; madeFGoal = 99;
	attemptFGoal = 999; made3PTS = 99; attempt3PTS = 999; madeFT = 99; attemptFT = 99;
	REB = 999; AST = 999; STL = 999; BLK = 999; TO = 999; PF = 999; } 
	Game(bool WL, string oppT, bool pG, int m, int p, int mFG, int aFG, int m3PTS,
	int a3PTS, int mFT, int aFT, int r, int a, int s, int b, int t, int pF) {
		winLoss = WL; oppTeam = oppT; playedInGame = pG; MIN = m; PTS = p; madeFGoal = mFG;
		attemptFGoal = aFG; made3PTS = m3PTS; attempt3PTS = a3PTS;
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
	//constructors
	Player() { team = { "NOT", "No Team" }; name = "Nobody"; age = 999; playerNum = 100; }
	Player(array<string, 2> t, string n, int a, int pN) { team = t; name = n; age = a;  playerNum = pN; }
	// Set/Get



	void insertGame(Game g) { Games.push_back(g); }

	void print() {
		cout << team[0] << " "  << team[1] << " " << name << " age " << age << " #" << playerNum << endl;

		auto gm = Games.at(0);
		cout << "Data from first game " << endl;
		cout << "oppTeam: " << gm.oppTeam << " played?:" << gm.playedInGame << " MIN:"
		<< gm.MIN << " PTS:" << gm.PTS << " FG:" << gm.madeFGoal << "/" << gm.attemptFGoal
		<< " 3PTS:" << gm.made3PTS << "/" << gm.attempt3PTS << " FT:" << gm.madeFT << "/"
		<< gm.attemptFT << " REB:" << gm.REB << " AST:" << gm.AST << " STL:" << gm.STL <<
		" BLK:" << gm.BLK << " TO:" << gm.TO << " PF:" << gm.PF << endl;

	}

};

int menuInput(int i);

int main()
{
	vector<string> playerFiles = { "VWembanyama.txt", "SCastle.txt"};

	Player player1;

	Game game1;
	//player1.insertGame(game1);
	//player1.print();
	
	ifstream fin;
	fin.open("VWembanyama.txt");
	if (fin.good()) {
		for (int i = 0; i < playerFiles.size(); i++) {
			
			cout << "Opening " << playerFiles.at(0) << endl;
			
			Game tempGame;
			
			string abreviation;
			getline(fin, abreviation);
			string teamName;
			getline(fin, teamName);
			
			array<string, 2> tempArray = {abreviation, teamName};
			
			string playerName;
			getline(fin, playerName);
			cout << playerName << endl;
			int age;
			fin >> age;
			int playerNum;
			fin >> playerNum;
			Player tempPlayer(tempArray, playerName, age, playerNum);
			//fin.ignore();
			
			bool winLoss;
			fin >> winLoss;


			string oppTeam;
			getline(fin, tempGame.oppTeam);
			tempGame.oppTeam = oppTeam;
			cout << tempGame.oppTeam << endl;
			

			int MIN;
			fin >> MIN;
			tempGame.MIN = MIN;
			cout << tempGame.MIN << endl;
			//int PTS;
			fin >> tempGame.PTS;
			cout << tempGame.PTS << endl;
			//int mFG;
			fin >> tempGame.madeFGoal;
			//int aFG;
			fin >> tempGame.attemptFGoal;
			//int m3PTS;
			fin >> tempGame.made3PTS;
			//int a3PTS;
			fin >> tempGame.attempt3PTS;
			//int mFT;
			fin >> tempGame.madeFT;
			//int aFT;
			fin >> tempGame.attemptFT;
			fin >> tempGame.REB;
			fin >> tempGame.STL;
			fin >> tempGame.BLK;
			fin >> tempGame.TO;
			fin >> tempGame.PF;
			
			fin.ignore();

			tempPlayer.insertGame(tempGame);
			tempPlayer.print();


			//City temp(state, name, pop, popRate);

			//rM[r][i].push_back(temp);
			
		}
	}
	fin.close();
	
	
	
	int input = 0;
	while (input != 7) {

		input = menuInput(7);

		switch (input) {
		case 1: 
			//Search Player -> player menu
			break;
		case 2: 
			//Pick 2 players to compre
			break;
		
		case 3: 
			//Leaderboard -> Leaderboard menu
			break;
		
		case 4: 
			//Print team roster
			break;
		
		case 5: 
			//
			break;
		
		case 6: 
			//
			break;
		
		default: break;

		}
	}

	return 0;

}

int menuInput(int i) {
	int in = 0;
	while (in < 1 || in > i) {
		cout << "Choose: ";
		cin >> in;
		if (in < 1 || in > i)
			cout << "Invalid input\n" << endl;
	}
	return in;
}

