// StatsSets.h

#ifndef NBASTATSSETS_H
#define NBASTATSSETS_H
#include <iostream>
#include <string>

#include<list>
#include<map>
#include<set>
#include<vector>
#include<array>
#include<tuple>

#include <algorithm>
#include <numeric>
#include <fstream>
#include <iomanip>
#include <cctype>
using namespace std;
const int GAMESMEASURED = 10;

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
	Game() {
		winLoss = 0; oppTeam = "N/A"; playedInGame = 0; MIN = 999; PTS = 999; madeFGoal = 99;
		attemptFGoal = 999; made3PTS = 99; attempt3PTS = 999; madeFT = 99; attemptFT = 99;
		REB = 999; AST = 999; STL = 999; BLK = 999; TO = 999; PF = 999;
	}

	Game(bool WL, string oppT, bool pG, int m, int p, int mFG, int aFG, int m3PTS,
		int a3PTS, int mFT, int aFT, int r, int a, int s, int b, int t, int pF) {
		winLoss = WL; oppTeam = oppT; playedInGame = pG; MIN = m; PTS = p; madeFGoal = mFG;
		attemptFGoal = aFG; made3PTS = m3PTS; attempt3PTS = a3PTS; madeFT = mFT; attemptFT = aFT;
		REB = r; AST = a; STL = s; BLK = b; TO = t; PF = pF;
	}
};

struct comparator {
	string name;
	int x;
	double y;
	//comparator() { name = ""; x = 0; y = 0; }
	//comparator(string n, int i) { name = n; x = i; }
	comparator(string n, double d, int i) { name = n; y = d; x = i; }
	comparator(string n, double d) { name = n; y = d; }
	int getX() { return x; }
	int getY() { return y; }
	bool operator< (const comparator& other) const {
		return y > other.y;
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
	string getName() { return name; }
	string getAbreviation() { return team[0]; }
	string getTeamName() { return team[1]; }
	string getOppTeamName(int i) { Game n = Games[i]; return n.oppTeam; }

	int getPlayerNum() { return playerNum; }
	int getAge() { return age; }
	int getGamesPlayed() {
		int x = 0;
		for (Game g : Games) if (g.playedInGame)x++;
		return x;
	}

	int getWins() {
		int x = 0;
		for (Game g : Games) if (g.winLoss)x++;
		return x;
	}

	void insertGame(Game g) { Games.push_back(g); }

	//Averages
	double averageMIN() {
		double average = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.MIN; });
		return average / getGamesPlayed();
	}

	double averagePTS() {
		double average = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.PTS; });
		return average / getGamesPlayed();
	}

	double averageREB() {
		double average = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.REB; });
		return average / getGamesPlayed();
	}

	double averageAST() {
		double average = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.AST; });
		return average / getGamesPlayed();
	}

	double averageSTL() {
		double average = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.STL; });
		return average / getGamesPlayed();
	}

	double averageBLK() {
		double average = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.BLK; });
		return average / getGamesPlayed();
	}

	double averageTO() {
		double average = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.TO; });
		return average / getGamesPlayed();
	}

	double averagePF() {
		double average = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.PF; });
		return average / getGamesPlayed();
	}

	//Totals

	int totalMIN() {
		int total = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.MIN; });
		return total;
	}

	int totalPTS() {
		int total = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.PTS; });
		return total;
	}

	int totalFGmade() {
		int total = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.madeFGoal; });
		return total;
	}

	int total3PTSmade() {
		int total = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.made3PTS; });
		return total;
	}

	int totalFTmade() {
		int total = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.madeFT; });
		return total;
	}

	int totalFGattempt() {
		int total = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.attemptFGoal; });
		return total;
	}

	int total3PTSattempt() {
		int total = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.attempt3PTS; });
		return total;
	}

	int totalFTattempt() {
		int total = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.attemptFT; });
		return total;
	}

	int totalREB() {
		int total = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.REB; });
		return total;
	}

	int totalAST() {
		int total = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.AST; });
		return total;
	}

	int totalSTL() {
		int total = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.STL; });
		return total;
	}
	
	int totalBLK() {
		int total = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.BLK; });
		return total;
	}

	int totalTO() {
		int total = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.TO; });
		return total;
	}

	int totalPF() {
		int total = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.PF; });
		return total;
	}

	//Percentages

	double FGpercentage() {
		double made = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.madeFGoal; });
		double attempt = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.attemptFGoal; });
		if (attempt == 0) return 0;
		double percentage = (made / attempt) * 100;
		return percentage;
	}
	double ThreePTpercentage() {
		double made = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.made3PTS; });
		double attempt = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.attempt3PTS; });
		if (attempt == 0) return 0;
		double percentage = (made / attempt) * 100;
		return percentage;
	}
	double FTpercentage() {
		double made = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.madeFT; });
		double attempt = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.attemptFT; });
		if (attempt == 0) return 0;
		double percentage = (made / attempt) * 100;
		return percentage;
	}


	//Prints
	void printRaw() {
		cout << team[0] << " " << team[1] << " " << name << " age " << age << " #" << playerNum << endl;

		for (int i = 0; i < GAMESMEASURED; i++) {
			Game gm = Games.at(i);
			cout << "Data from game #" << i + 1 << endl;
			cout << "oppTeam: " << gm.oppTeam << " played?:" << gm.playedInGame << " MIN:"
				<< gm.MIN << " PTS:" << gm.PTS << " FG:" << gm.madeFGoal << "/" << gm.attemptFGoal
				<< " 3PTS:" << gm.made3PTS << "/" << gm.attempt3PTS << " FT:" << gm.madeFT << "/"
				<< gm.attemptFT << " REB:" << gm.REB << " AST:" << gm.AST << " STL:" << gm.STL <<
				" BLK:" << gm.BLK << " TO:" << gm.TO << " PF:" << gm.PF << endl;
		}
	}

	void printAllGamesAverages() {
		cout << setprecision(3);
		cout << "  " << name << " #" << playerNum << " Age:" << age << " ||" << team[1] << "|| " << getGamesPlayed() << "/" << GAMESMEASURED << " games" << endl;
		cout << " MIN:" << averageMIN() << " PTS:" << averagePTS() << " FG%:" << FGpercentage() << " 3PTS%:" << ThreePTpercentage()
			<< " FT%:" << FTpercentage() << " REB:" << averageREB() << " AST:" << averageAST() << " STL:" << averageSTL() << " BLK:"
			<< averageBLK() << " TO:" << averageTO() << " PF:" << averagePF() << endl;
	}

	void printAllGamesAveragesSimple() {
		cout << setprecision(3);
		cout << "  " << name << " #" << playerNum << " Age:" << age << endl;
		cout << " MIN:" << averageMIN() << " PTS:" << averagePTS() << " FG%:" << FGpercentage() << " 3PTS%:" << ThreePTpercentage()
			<< " FT%:" << FTpercentage() << " REB:" << averageREB() << " AST:" << averageAST() << " STL:" << averageSTL() << " BLK:"
			<< averageBLK() << " TO:" << averageTO() << " PF:" << averagePF() << endl;
	}

	void printGameStats(int i) {
		Game gm = Games.at(i);
		cout << "Game:" << i + 1 << " ||" << team[1] << " vs " << gm.oppTeam << "|| " << name << " #" << playerNum << " Age:" << age;
		if (gm.playedInGame == 0) cout << "  *DID NOT PLAY*";
		cout << endl << " MIN:" << gm.MIN << " PTS:" << gm.PTS << " FG:" << gm.madeFGoal << "/" << gm.attemptFGoal << " 3PTS:"
			<< gm.made3PTS << "/" << gm.attempt3PTS << " FT:" << gm.madeFT << "/" << gm.attemptFT << " REB:" << gm.REB << " AST:"
			<< gm.AST << " STL:" << gm.STL << " BLK:" << gm.BLK << " TO:" << gm.TO << " PF:" << gm.PF << endl << endl;
	}

	void printAllGameStatLines() {

		for (int i = 0; i < Games.size(); i++) {
			Game gm = Games.at(i);
			cout << "Game:" << i + 1 << " ||" << team[0] << " vs " << gm.oppTeam << "|| " << name << " #" << playerNum << " Age:" << age;
			if (gm.playedInGame == 0) cout << "  *DID NOT PLAY*";
			cout << endl << " MIN:" << gm.MIN << " PTS:" << gm.PTS << " FG:" << gm.madeFGoal << "/" << gm.attemptFGoal << " 3PTS:"
				<< gm.made3PTS << "/" << gm.attempt3PTS << " FT:" << gm.madeFT << "/" << gm.attemptFT << " REB:" << gm.REB << " AST:"
				<< gm.AST << " STL:" << gm.STL << " BLK:" << gm.BLK << " TO:" << gm.TO << " PF:" << gm.PF << endl << endl;
		}

	}

	void printStatLineSimple(int i) {
		Game gm = Games.at(i);
		cout << name << " #" << playerNum << " :";
		if (gm.playedInGame == 0) cout << "  *DID NOT PLAY*";
		else {
			cout << " MIN:" << gm.MIN << " PTS:" << gm.PTS << " FG:" << gm.madeFGoal << "/" << gm.attemptFGoal << " 3PTS:"
				<< gm.made3PTS << "/" << gm.attempt3PTS << " FT:" << gm.madeFT << "/" << gm.attemptFT << " REB:" << gm.REB << " AST:"
				<< gm.AST << " STL:" << gm.STL << " BLK:" << gm.BLK << " TO:" << gm.TO << " PF:" << gm.PF;
		}
	}

	bool operator< (const Player& other) const {
		return age > other.age;
	}

};


//Total Sets 

multiset<comparator> setTotalMIN(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.totalMIN());
		playerSet.insert(sort);
	}
	return playerSet;
}

multiset<comparator> setTotalPTS(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.totalPTS());
		playerSet.insert(sort);
	}
	return playerSet;
}

multiset<comparator> setTotalFG(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.totalFGmade(), p.totalFGattempt());
		playerSet.insert(sort);
	}
	return playerSet;
}

multiset<comparator> setTotal3PTS(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.total3PTSmade(), p.total3PTSattempt());
		playerSet.insert(sort);
	}
	return playerSet;
}

multiset<comparator> setTotalFT(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.totalFTmade(), p.totalFTattempt());
		playerSet.insert(sort);
	}
	return playerSet;
}

multiset<comparator> setTotalREB(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.totalREB());
		playerSet.insert(sort);
	}
	return playerSet;
}

multiset<comparator> setTotalAST(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.totalAST());
		playerSet.insert(sort);
	}
	return playerSet;
}

multiset<comparator> setTotalSTL(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.totalSTL());
		playerSet.insert(sort);
	}
	return playerSet;
}

multiset<comparator> setTotalBLK(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.totalBLK());
		playerSet.insert(sort);
	}
	return playerSet;
}

multiset<comparator> setTotalTO(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.totalTO());
		playerSet.insert(sort);
	}
	return playerSet;
}

multiset<comparator> setTotalPF(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.totalPF());
		playerSet.insert(sort);
	}
	return playerSet;
}

//Average and Percentage Sets 
multiset<comparator> setAverageMIN(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.averagePTS());
		playerSet.insert(sort);
	}
	return playerSet;
}

multiset<comparator> setAveragePTS(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.averagePTS());
		playerSet.insert(sort);
	}
	return playerSet;
}

multiset<comparator> setPercentageFG(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.FGpercentage());
		playerSet.insert(sort);
	}
	return playerSet;
}

multiset<comparator> setPercentage3PTS(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.ThreePTpercentage());
		playerSet.insert(sort);
	}
	return playerSet;
}

multiset<comparator> setPercentageFT(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.FTpercentage());
		playerSet.insert(sort);
	}
	return playerSet;
}

multiset<comparator> setAverageREB(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.averageREB());
		playerSet.insert(sort);
	}
	return playerSet;
}

multiset<comparator> setAverageAST(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.averageAST());
		playerSet.insert(sort);
	}
	return playerSet;
}

multiset<comparator> setAverageSTL(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.averageSTL());
		playerSet.insert(sort);
	}
	return playerSet;
}

multiset<comparator> setAverageBLK(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.averageBLK());
		playerSet.insert(sort);
	}
	return playerSet;
}

multiset<comparator> setAverageTO(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.averageTO());
		playerSet.insert(sort);
	}
	return playerSet;
}

multiset<comparator> setAveragePF(vector<Player> pV) {
	multiset<comparator> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.averagePF());
		playerSet.insert(sort);
	}
	return playerSet;
}

//Miscelaunueos
multiset<Player> setSortAGE(vector<Player> pV) {
	multiset<Player> playerSet;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		playerSet.insert(p);
	}
	return playerSet;
}


#endif