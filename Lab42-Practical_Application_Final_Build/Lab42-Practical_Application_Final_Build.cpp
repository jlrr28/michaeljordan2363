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

//const int GAMESMEASURED = 10;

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
			choice = 0;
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

void printSetAverages(multiset<comparator> pS) {
	cout << setprecision(3);
	for (auto value : pS) {
		cout << value.y << " " << value.name << endl;
	}
}

void printSetTwoValue(multiset<comparator> pS) {
	cout << setprecision(3);
	for (auto value : pS) {
		cout << value.y << "/" << value.x << "||" << value.name << endl;
	}
}

void printSet(multiset<comparator> pS) {
	cout << setprecision(3);
	for (auto value : pS) {
		cout << value.y << "||" << value.name << endl;
	}
}

void sortStatsMenu(vector<Player> pV) {
	cout << "                      |||SELECT STAT TO SORT BY|||" << endl;
	cout << "           [PTS][FG][3PTS][FT][REB][AST][STL][BLK][TO][PF]" << endl;
	//cin.ignore();
	string choice;
	while (choice != "X") {
		cout << "TYPE aSTAT IN FRONT FOR AVERAGES || TYPE tSTAT IN FRONT FOR TOTALS || X TO QUIT" << endl;
		getline(cin, choice); 
		if (choice == "aPTS") printSet(setAveragePTS(pV));
		if (choice == "aFG") printSet(setPercentageFG(pV));
		if (choice == "a3PTS") printSet(setPercentage3PTS(pV));
		if (choice == "aFT") printSet(setPercentageFT(pV));
		if (choice == "aREB") printSet(setAverageREB(pV));
		if (choice == "aAST") printSet(setAverageAST(pV));
		if (choice == "aSTL") printSet(setAverageSTL(pV));
		if (choice == "aBLK") printSet(setAverageBLK(pV));
		if (choice == "aTO") printSet(setAverageTO(pV));
		if (choice == "aPF") printSet(setAveragePF(pV));
	
		if (choice == "tPTS") printSet(setTotalPTS(pV));
		if (choice == "tFG") printSet(setTotalFG(pV));
		if (choice == "t3PTS") printSet(setTotal3PTS(pV));
		if (choice == "tFT") printSet(setTotalFT(pV));
		if (choice == "tREB") printSet(setTotalREB(pV));
		if (choice == "tAST") printSet(setTotalAST(pV));
		if (choice == "tSTL") printSet(setTotalSTL(pV));
		if (choice == "tBLK") printSet(setTotalBLK(pV));
		if (choice == "tTO") printSet(setTotalTO(pV));
		if (choice == "tPF") printSet(setTotalPF(pV));
	}

}

void leaderBoardMenu(vector<Player> pV, map<int, list<Player>> pH) {

	vector<Player> customVector;

	int choice = 0;
	cout << "[1]Leaderboard all Players\n" << "[2]Custom Leaderboard\n"
	<< "[3]Leave Menu\n";
	choice = menuInput(3);
	switch (choice) {
	case 1: {
		cin.ignore();
		sortStatsMenu(pV);
		break;
	}
	case 2: {
		int input = 0;
		while (input != 2) {
			cout << "\n[1]Add player [2]Generate Leaderboard\n";
			input = menuInput(2);

			switch (input) {
			case 1: {
				cin.ignore();
				Player player = playerSearch(pH);
				if (player.getName() != "") {
					customVector.push_back(player);
				}
			}
			default:
				break;
			}
		}
		if (!customVector.empty()) {
			cout << customVector.size() << " PLAYERS INPUT" << endl;
			sortStatsMenu(customVector);
		}
		else cout << "Custom Leader Board empty" << endl;

		break;
	}
	case 3: {
		break;
	}
	default:
		break;

	}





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
			leaderBoardMenu(playerVec, playerHash);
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
		while (!(cin >> in)) {
			cout << "Invalid input, choose a number" << endl;
			cin.clear();
			cin.ignore(10000, '\n');
		}
		if (in < 1 || in > i)
			cout << "Invalid input\n" << endl;
	}
	return in;
}

