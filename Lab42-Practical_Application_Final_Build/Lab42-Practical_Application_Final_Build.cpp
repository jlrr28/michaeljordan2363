#include <string>

#include<list>
#include<map>
#include<set>
#include<vector>
#include<array>
#include<tuple>

#include <algorithm>
#include <iostream>
#include <numeric>
#include <fstream>
#include <iomanip>
#include <cctype>
#include "NBAStatSets.h"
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

	int totalPTS() {
		int total = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.PTS; });
		return total;
	}

	int total3PTS() {
		int total = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.made3PTS; });
		return total;
	}

	//Percentages

	double FGpercentage() {
		double made = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.madeFGoal; });
		double attempt = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.attemptFGoal; });
		double percentage = (made / attempt) * 100;
		return percentage;
	}
	double ThreePTpercentage() {
		double made = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.made3PTS; });
		double attempt = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.attempt3PTS; });
		double percentage = (made / attempt) * 100;
		return percentage;
	}
	double FTpercentage() {
		double made = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.madeFT; });
		double attempt = accumulate(Games.begin(), Games.end(), 0, [](int a, Game& g) { return a + g.attemptFT; });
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
		return age < other.age;
	}

};

int gen_hash_index(string str) {
	int aSum = 0;
	for (int i = 0; i < str.length(); i++) {
		str.at(i) = char(tolower(str.at(i)));
		aSum += (int)str.at(i);
	};
	return aSum;
}

string lower(string str) {
	for (int i = 0; i < str.length(); i++) {
		str.at(i) = char(tolower(str.at(i)));
	};
	return str;
}

int menuInput(int i);

void playerMenu(Player p) {
	cout << "|| " << p.getAbreviation() << " || " << p.getName() << " #" << p.getPlayerNum()
		<< " || " << endl;

	int choice = 0;
	while (choice != 4) {
		cout << "[1]Pick A Game\n" << "[2]Print All Game Stat Lines\n"
			<< "[3]Print All Game Averages\n" << "[4] Leave Menu\n";
		choice = menuInput(4);
		switch (choice) {
		case 1: {
			cout << p.getName() << " Pick Game 1 to " << GAMESMEASURED << endl;
			choice = menuInput(GAMESMEASURED);
			p.printGameStats(choice - 1);
			break;
		}
		case 2: {
			p.printAllGameStatLines();
			cout << "AVERAGES AND PERCENTAGES FROM " << GAMESMEASURED << endl;
			p.printAllGamesAverages();
			break;
		}
		case 3: {
			p.printAllGamesAverages();
			break;
		}
		default:
			break;

		}
	}
}

void teamMenu(list<Player> t) {
	Player first = t.front();
	cout << "|| " << first.getAbreviation() << " || " << first.getTeamName() << " || "
		<< t.size() << " player input to roster ||\n";
	int choice = 0;
	while (choice != 4) {
		cout << "[1]Print Roster\n" << "[2]Pick Game\n"
			<< "[3]Print All Game Averages\n" << "[4]Leave Menu\n";
		choice = menuInput(4);
		switch (choice) {
		case 1: {
			for (Player p : t) {
				cout << "|| " << p.getName() << " #" << p.getPlayerNum() << endl;
			}
			break;
		}
		case 2: {
			cout << " Pick Game 1 to " << GAMESMEASURED << endl;
			choice = menuInput(GAMESMEASURED);
			cout << first.getTeamName() << " Game " << choice << " vs " << first.getOppTeamName(choice - 1) << endl;
			cout << setfill('-') << setw(100) << "\n";
			for (Player p : t) {
				p.printStatLineSimple(choice - 1);
				cout << endl;
				cout << setfill('-') << setw(100) << "\n";
			}

			break;
		}
		case 3: {
			cout << first.getTeamName() << " " << GAMESMEASURED << " Game Stats\n";
			cout << setfill('-') << setw(100) << "\n";
			for (Player p : t) {
				p.printAllGamesAveragesSimple();
				cout << setfill('-') << setw(100) << "\n";
			}
			break;
		}
		default:
			break;

		}
	}
}

void inputPlayers(vector<Player>& pV, map<string, list<Player>>& tM, map<int, list<Player>>& pH, string f) {
	ifstream fin;
	fin.open(f);
	if (fin.good()) {
		//cout << "Opening " << playerFiles.at(i) << endl;

		string abreviation;
		getline(fin, abreviation);
		string teamName;
		getline(fin, teamName);

		array<string, 2> tempArray = { abreviation, teamName };
		string playerName;
		getline(fin, playerName);

		int age;
		fin >> age;
		int playerNum;
		fin >> playerNum;
		Player tempPlayer(tempArray, playerName, age, playerNum);

		for (int j = 0; j < GAMESMEASURED; j++) {
			bool winLoss;
			fin >> winLoss;

			fin.ignore();
			string oppTeam;
			getline(fin, oppTeam);

			bool played;
			fin >> played;
			int MIN;
			fin >> MIN;
			int PTS;
			fin >> PTS;

			int mFG;
			fin >> mFG;
			int aFG;
			fin >> aFG;

			int m3PTS;
			fin >> m3PTS;
			int a3PTS;
			fin >> a3PTS;

			int mFT;
			fin >> mFT;
			int aFT;
			fin >> aFT;

			int REB;
			fin >> REB;
			int AST;
			fin >> AST;
			int STL;
			fin >> STL;
			int BLK;
			fin >> BLK;
			int TO;
			fin >> TO;
			int PF;
			fin >> PF;

			fin.ignore();

			Game tempGame(winLoss, oppTeam, played, MIN, PTS, mFG, aFG, m3PTS, a3PTS, mFT, aFT, REB, AST, STL, BLK, TO, PF);
			tempPlayer.insertGame(tempGame);
		}
		pV.push_back(tempPlayer);
		tM[tempPlayer.getAbreviation()].push_back(tempPlayer);
		pH[gen_hash_index(tempPlayer.getName())].push_back(tempPlayer);
	}
	fin.close();
}

Player playerSearch(map<int, list<Player>>pH) {

	//cin.ignore();
	string s;
	cout << "Enter Name (Case Doesn't Matter)" << endl;
	getline(cin, s);

	int searchKey = gen_hash_index(s);
	auto it = pH.find(searchKey);
	Player p;
	if (it != pH.end()) {
		//cout << "Found key " << s << " , outputting contents." << endl;
		auto findList = pH.at(searchKey);
		for (auto it : findList) {
			if (lower(it.getName()) == lower(s)) {
				//cout << it.getName() << endl;
				return it;
			}
		}
	}
	else
		cout << "Player " << s << " not found. Check Spelling." << endl;

}

void printPlayerComparison(Player p1, Player p2) {
	string chk = "\xfb";
	string stringLength = p1.getName();
	int spaces = stringLength.size();
	cout << spaces << endl;
	//string space = setw(spaces.size());
	//cout << setfill(' ') << setw(spaces) <<  "BBB" << "\n";
	cout << p1.getName() << " || " << p2.getName() << endl;

	cout << " MIN: ";
	if (p1.averageMIN() > p2.averageMIN()) cout << chk << p1.averageMIN() << " || " << p2.averageMIN() << endl;
	else cout << " " << p1.averageMIN() << " || " << p2.averageMIN() << chk << endl;

	cout << " PTS: ";
	if (p1.averagePTS() > p2.averagePTS()) cout << chk << p1.averagePTS() << " || " << p2.averagePTS() << endl;
	else cout << " " << p1.averagePTS() << " || " << p2.averagePTS() << chk << endl;

	cout << " FG%: ";
	cout << setprecision(3);
	if (p1.FGpercentage() > p2.FGpercentage()) cout << chk << p1.FGpercentage() << " || " << p2.FGpercentage() << endl;
	else cout << " " << p1.FGpercentage() << " || " << p2.FGpercentage() << chk << endl;

	cout << "3PT%: ";
	if (p1.ThreePTpercentage() > p2.ThreePTpercentage()) cout << chk << p1.ThreePTpercentage() << " || " << p2.ThreePTpercentage() << endl;
	else cout << " " << p1.ThreePTpercentage() << " || " << p2.ThreePTpercentage() << chk << endl;

	cout << " FT%: ";
	if (p1.FTpercentage() > p2.FTpercentage()) cout << chk << p1.FTpercentage() << " || " << p2.FTpercentage() << endl;
	else cout << " " << p1.FTpercentage() << " || " << p2.FTpercentage() << chk << endl;

	cout << "REB: ";
	if (p1.averageREB() > p2.averageREB()) cout << chk << p1.averageREB() << " || " << p2.averageREB() << endl;
	else cout << " " << p1.averageREB() << " || " << p2.averageREB() << chk << endl;

	cout << "AST: ";
	if (p1.averageAST() > p2.averageAST()) cout << chk << p1.averageAST() << " || " << p2.averageAST() << endl;
	else cout << " " << p1.averageAST() << " || " << p2.averageAST() << chk << endl;

	cout << "STL: ";
	if (p1.averageSTL() > p2.averageSTL()) cout << chk << p1.averageSTL() << " || " << p2.averageSTL() << endl;
	else cout << " " << p1.averageSTL() << " || " << p2.averageSTL() << chk << endl;

	cout << "BLK: ";
	if (p1.averageBLK() > p2.averageBLK()) cout << chk << p1.averageBLK() << " || " << p2.averageBLK() << endl;
	else cout << " " << p1.averageBLK() << " || " << p2.averageBLK() << chk << endl;

	cout << " TO: ";
	if (p1.averageTO() > p2.averageTO()) cout << chk << p1.averageTO() << " || " << p2.averageTO() << endl;
	else cout << " " << p1.averageTO() << " || " << p2.averageTO() << chk << endl;

	cout << " PF: ";
	if (p1.averagePF() > p2.averagePF()) cout << chk << p1.averagePF() << " || " << p2.averagePF() << endl;
	else cout << " " << p1.averagePF() << " || " << p2.averagePF() << chk << endl;

}

void printSet(multiset<comparator> pS) {
	cout << setprecision(3);
	for (auto value : pS) {
		cout << value.y << " " << value.name << endl;
	}
}

multiset<comparator> setTotal3Points(vector<Player> pV) {
	multiset<comparator> playerSet;
	cout << "TOTAL 3 POINT LEADER BOARD" << endl;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.ThreePTpercentage());
		playerSet.insert(sort);
	}
	return playerSet;
}

multiset<comparator> setTotal3Points(vector<Player> pV) {
	multiset<comparator> playerSet;
	cout << "TOTAL 3 POINT LEADER BOARD" << endl;
	for (int i = 0; i < pV.size(); i++) {
		Player p = pV.at(i);
		comparator sort(p.getName(), p.ThreePTpercentage());
		playerSet.insert(sort);
	}
	return playerSet;
}

void leaderBoardMenu(vector<Player> pV) {

	printSet(setTotal3Points(pV));

}

int main()
{
	vector<string> playerFiles = { "VWembanyama10.txt", "SCastle10.txt", "DVassel.txt", "DHarper.txt",
	"DFox.txt", "GSantos.txt", "BPodziemski.txt", "Curry.txt", "DGreen.txt", "YLendeborg.txt",
	"JSmithJr.txt", "ASengun.txt", "FVanVleet.txt", "KDurant.txt", "AThompson.txt", "JLaravia.txt",
	"LDoncic10.txt", "WKessler.txt", "AReaves.txt", "MThybulle.txt", "testPlayer.txt" };

	vector<Player> playerVec;
	map<string, list<Player>> teamMap;
	map<int, list<Player>> playerHash;

	for (int i = 0; i < playerFiles.size(); i++) {
		inputPlayers(playerVec, teamMap, playerHash, playerFiles.at(i));
	}
	/*
	cout << "PRINTING MAP CONTENTS" << endl;
	for (auto pair : teamMap) {
		cout << "TEAM:" << pair.first << endl;
		for (auto player : teamMap.at(pair.first)) {
			cout << player.getName() << endl;

		}
		cout << endl;
	}

	cout << "PRINTING PLAYER HASH CONTENTS" << endl;
	for (auto pair : playerHash) {
		cout << "Player Key:" << pair.first << endl;
		for (auto player : playerHash.at(pair.first)) {
			cout << player.getName() << endl;

		}
		cout << endl;
	}*/

	/*
	multiset<comparator> playerSet;
	cout << "Vector " << playerVec.size() << endl;
	
	
	for (int i = 0; i < playerVec.size(); i++) {
		Player p = playerVec.at(i);
		comparator sort(p.getName(), p.averagePTS());
		playerSet.insert(sort);
	}

	cout << "POINT PER GAME PERCENTAGE LEADER BOARD" << endl;
	printSet(playerSet);


	for (int i = 0; i < playerVec.size(); i++) {
		Player p = playerVec.at(i);
		comparator sort(p.getName(), p.totalPTS());
		playerSet.insert(sort);
	}

	cout << "TOTAL POINTS LEADER BOARD: " << GAMESMEASURED << " GAMES" << endl;
	printSet(playerSet);


	cout << "3 POINT PERCENTAGE LEADER BOARD" << endl;
	for (int i = 0; i < playerVec.size(); i++) {
		Player p = playerVec.at(i);
		comparator sort(p.getName(), p.ThreePTpercentage());
		playerSet.insert(sort);
	}

	printSet(playerSet);

	cout << "TOTAL 3 POINT LEADER BOARD" << endl;
	for (int i = 0; i < playerVec.size(); i++) {
		Player p = playerVec.at(i);
		comparator sort(p.getName(), p.ThreePTpercentage());
		playerSet.insert(sort);
	}

	printSet(playerSet);
	*/

	cout << playerVec.size() << " players input" << endl;
	cout << "NBA STATS PROGRAM" << endl;

	int input = 0;
	while (input != 7) {

		cout << "\n[1]Player Search\n" << "[2]Compare Players\n"
			<< "[3]Team Menu\n" << "[4]Leader Board\n" << "[5] \n";

		input = menuInput(7);

		switch (input) {
		case 1: {
			/*
			cout << "Player Search Menu (temporary, search by name when hash is implemented), pick index" << endl;
			for (int i = 0; i < playerVec.size(); i++) {
				Player p = playerVec.at(i);
				cout << p.getName() << " index (" << i + 1 << ")\n";
			}
			//int choice = menuInput(playerVec.size());
			*/
			//if(playerSearch(playerHash, search))
			cin.ignore();

			Player p = playerSearch(playerHash);
			if (p.getName() != "") playerMenu(p);

			//Player p = playerVec.at(choice - 1);

			//cout << "Average points " << p.averagePTS() << endl;
			break;
		}
		case 2: {
			cout << "Pick First Player" << endl;
			cin.ignore();
			Player player1 = playerSearch(playerHash);
			if (player1.getName() != "") {
				cout << "Pick Second Player" << endl;
				Player player2 = playerSearch(playerHash);
				if (player2.getName() != "") printPlayerComparison(player1, player2);
			}

			break;
		}
		case 3: {//Team menu
			cout << " || ";
			for (auto key : teamMap) cout << key.first << " || ";
			cout << endl << "Enter Team to Search" << endl;
			cin.ignore();
			string search;
			getline(cin, search);
			auto it = teamMap.find(search);
			//Player p;
			if (it != teamMap.end()) {
				cout << "Found key " << search << " " << endl;
				teamMenu(teamMap.at(search));
			}
			else
				cout << "Team " << search << " not found." << endl;

			break;
		}
		case 4:
			leaderBoardMenu(playerVec);
			break;
		case 5:
			//
			cout << "coming soon" << endl;
			break;

		case 6:
			//
			cout << "coming soon" << endl;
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

