#include <string>
#include<list>
#include<map>
#include<set>
#include<vector>
#include<array>
#include <algorithm>
#include <iostream>
#include <numeric>
#include <fstream>
#include <iomanip>
#include <cctype>
#include "NBAStatSets.h"
using namespace std;

int gen_hash_index(string str);

string lower(string str);

int menuInput(int i);

void playerMenu(Player p);

void teamMenu(list<Player> t);

void inputPlayers(vector<Player>& pV, map<string, list<Player>>& tM, map<int, list<Player>>& pH, string f);

Player playerSearch(map<int, list<Player>>pH);

void printPlayerComparison(Player p1, Player p2);

void printSetTwoValues(multiset<comparator> pS);

void printSet(multiset<comparator> pS);

void printSet(multiset<Player> pS);

void printSetPercentages(multiset<comparator> pS);

void sortStatsMenu(vector<Player> pV);

void leaderBoardMenu(vector<Player> pV, map<int, list<Player>> pH);

int main()
{
	vector<string> playerFiles = { "VWembanyama10.txt", "SCastle10.txt", "DVassel.txt", "DHarper.txt",
	"DFox.txt", "GSantos.txt", "BPodziemski.txt", "Curry.txt", "DGreen.txt", "YLendeborg.txt",
	"JSmithJr.txt", "ASengun.txt", "FVanVleet.txt", "KDurant.txt", "AThompson.txt", "JLaravia.txt",
	"LDoncic10.txt", "WKessler.txt", "AReaves.txt", "MThybulle.txt", "TMaxey.txt", "VEdgecombe.txt",
	"JEmbiid.txt", "JBrown.txt", "LJames.txt", "DAcuff.txt", "DHunter.txt", "DSabonis.txt", "KMurray.txt",
	"ZLaVine.txt","JTatum.txt","PGeorge.txt","JWalsh.txt","DWhite.txt","NQueta.txt","GAntetokounmpo.txt",
	"KThompson.txt", "DMitchell.txt", "AWiggins.txt","BAdebayo.txt"};

	vector<Player> playerVec;
	map<string, list<Player>> teamMap;
	map<int, list<Player>> playerHash;

	for (int i = 0; i < playerFiles.size(); i++) {
		inputPlayers(playerVec, teamMap, playerHash, playerFiles.at(i));
	}

	cout << playerVec.size() << " players input" << endl;
	cout << "NBA STATS PROGRAM:" << GAMESMEASURED << " MEASURED" << endl;

	int input = 0;
	while (input != 6) {

		cout << "\n[1]Player Search\n" << "[2]Compare Players\n"
		<< "[3]Team Menu\n" << "[4]Leader Board\n" << "[5]Print All Teams and Players\n"
		<< "[6]Exit program\n";

		input = menuInput(7);

		switch (input) {
		case 1: {//Player Search
			cin.ignore();
			Player p = playerSearch(playerHash);
			if (p.getName() != "") playerMenu(p);
			break;
		}
		case 2: {//Player Comparison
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
			if (it != teamMap.end()) {
				//cout << "Found key " << search << " " << endl;
				teamMenu(teamMap.at(search));
			}
			else
				cout << "Team " << search << " not found." << endl;

			break;
		}
		case 4:
			leaderBoardMenu(playerVec, playerHash);
			break;
		case 5: {
			for (auto key : teamMap) {
				list<Player> l = teamMap.at(key.first);
				Player p = l.front();
				cout << "||| " << p.getTeamName() << " ||| " << l.size() <<
				" in roster ||| " << p.getWins() << "/" << GAMESMEASURED 
				<< " games won |||" << endl;
				for (Player p : l) {
					cout << p.getName() << " #" << p.getPlayerNum() << " Age:" << p.getAge() << endl;
				}
				cout << endl;
			}
			break;
		}

		default: break;

		}
	}

	cout << "bye" << endl;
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
			choice = 0;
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
		<< t.size() << " players in roster || Games won " << first.getWins() << "/"
		<< GAMESMEASURED << endl;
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
			cout << first.getTeamName() << "|| Game " << choice << " vs " << first.getOppTeamName(choice - 1) << endl;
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

	string s;
	cout << "Enter Name (Case Doesn't Matter, apostophes,periods,etc do though)" << endl;
	getline(cin, s);

	int searchKey = gen_hash_index(s);
	auto it = pH.find(searchKey);
	Player p;
	if (it != pH.end()) {
		auto findList = pH.at(searchKey);
		for (auto it : findList) {
			if (lower(it.getName()) == lower(s)) {
				return it;
			}
			else cout << "Player " << s << " not found. Check Spelling." << endl;
		}
	}
	else
		cout << "Player " << s << " not found. Check Spelling." << endl;

}

void printPlayerComparison(Player p1, Player p2) {

	string chk = "\xfb";

	cout << p1.getName() << " || " << p2.getName() << endl;
	cout << setprecision(3);
	cout << " MIN: ";
	if (p1.averageMIN() > p2.averageMIN()) cout << chk << p1.averageMIN() << " || " << p2.averageMIN() << endl;
	else cout << " " << p1.averageMIN() << " || " << p2.averageMIN() << chk << endl;

	cout << " PTS: ";
	if (p1.averagePTS() > p2.averagePTS()) cout << chk << p1.averagePTS() << " || " << p2.averagePTS() << endl;
	else cout << " " << p1.averagePTS() << " || " << p2.averagePTS() << chk << endl;

	cout << " FG%: ";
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

void printSetTwoValues(multiset<comparator> pS) {
	cout << setprecision(3);
	int z = 1;
	for (auto value : pS) {
		cout << z++ << "||" << value.y << "/" << value.x << "||" << value.name << endl;
	}
}

void printSet(multiset<comparator> pS) {
	cout << setprecision(3);
	int x = 1;
	for (auto value : pS) {
		cout << x++ << "|| " << value.y << " ||" << value.name << endl;
	}
}

void printSet(multiset<Player> pS) {
	cout << setprecision(3);
	int x = 1;
	for (auto value : pS) {
		cout << x++ << "|| " << value.getAge() << " ||" << value.getName() << endl;
	}
}

void printSetPercentages(multiset<comparator> pS) {
	cout << setprecision(3);
	int x = 1;
	for (auto value : pS) {
		cout << x++ << "|| " << value.y << "% ||" << value.name << endl;
	}
}

void sortStatsMenu(vector<Player> pV) {
	cout << "                      |||SELECT STAT TO SORT BY|||" << endl;
	//cin.ignore();
	string choice;
	while (choice != "X") {
		cout << "    STATS[MIN][PTS][FG][3PTS][FT][REB][AST][STL][BLK][TO][PF]             [AGE]" << endl;
		cout << "TYPE aSTAT IN FRONT FOR AVERAGES || TYPE tSTAT IN FRONT FOR TOTALS || X TO QUIT" << endl;
		getline(cin, choice);
		if (choice == "AGE")
		{
			cout << "\n||  OLDEST  ||\n"; printSet(setSortAGE(pV));
		}

		if (choice == "aMIN")
		{
			cout << "\n||AVERAGE MINUTES PER GAMES||\n"; printSet(setAverageMIN(pV));
		}
		if (choice == "aPTS")
		{
			cout << "\n||AVERAGE POINTS PER GAMES||\n"; printSet(setAveragePTS(pV));
		}
		if (choice == "aFG")
		{
			cout << "\n||FIELD GOALS PERCENTAGE||\n"; printSetPercentages(setPercentageFG(pV));
		}
		if (choice == "a3PTS")
		{
			cout << "\n||3 POINTER PERCENTAGE||\n"; printSetPercentages(setPercentage3PTS(pV));
		}
		if (choice == "aFT")
		{
			cout << "\n||FREE THROW PERCENTAGE||\n"; printSetPercentages(setPercentageFT(pV));
		}
		if (choice == "aREB")
		{
			cout << "\n||AVERAGE REBOUNDS||\n"; printSet(setAverageREB(pV));
		}
		if (choice == "aAST")
		{
			cout << "\n||AVERAGE ASSISTS||\n"; printSet(setAverageAST(pV));
		}
		if (choice == "aSTL")
		{
			cout << "\n||AVERAGE STEALS||\n"; printSet(setAverageSTL(pV));
		}
		if (choice == "aBLK")
		{
			cout << "\n||AVERAGE BLOCKS||\n"; printSet(setAverageBLK(pV));
		}
		if (choice == "aTO")
		{
			cout << "\n||AVERAGE TURN OVERS||\n"; printSet(setAverageTO(pV));
		}
		if (choice == "aPF")
		{
			cout << "\n||AVERAGE PERSONAL FOULS||\n"; printSet(setAveragePF(pV));
		}

		if (choice == "tMIN")
		{
			cout << "\n||TOTAL MINUTES||\n"; printSet(setTotalMIN(pV));
		}
		if (choice == "tPTS")
		{
			cout << "\n||TOTAL POINTS||\n"; printSet(setTotalPTS(pV));
		}
		if (choice == "tFG")
		{
			cout << "\n||TOTAL FIELD GOALS||\n"; printSetTwoValues(setTotalFG(pV));
		}
		if (choice == "t3PTS")
		{
			cout << "\n||TOTAL THREE POINTERS||\n"; printSetTwoValues(setTotal3PTS(pV));
		}
		if (choice == "tFT")
		{
			cout << "\n||TOTAL FREE THROWS||\n"; printSetTwoValues(setTotalFT(pV));
		}
		if (choice == "tREB")
		{
			cout << "\n||TOTAL REBOUNDS||\n"; printSet(setTotalREB(pV));
		}
		if (choice == "tAST")
		{
			cout << "\n||TOTAL ASSISTS||\n"; printSet(setTotalAST(pV));
		}
		if (choice == "tSTL")
		{
			cout << "\n||TOTAL STEALS||\n"; printSet(setTotalSTL(pV));
		}
		if (choice == "tBLK")
		{
			cout << "\n||TOTAL BLOCKS||\n"; printSet(setTotalBLK(pV));
		}
		if (choice == "tTO")
		{
			cout << "\n||TOTAL TURN OVERS||\n"; printSet(setTotalTO(pV));
		}
		if (choice == "tPF")
		{
			cout << "\n||TOTAL PERSONAL FOULS||\n"; printSet(setTotalPF(pV));
		}
		cout << endl;
	}

}

void leaderBoardMenu(vector<Player> pV, map<int, list<Player>> pH) {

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
		vector<Player> customVector;
		int input = 0;
		while (input != 3) {
			cout << "[1] Add player [2] Generate Leaderboard [3] Exit\n";
			input = menuInput(3);

			switch (input) {
			case 1: {
				cin.ignore();
				Player player = playerSearch(pH);
				if (player.getName() != "") {
					cout << player.getName() << " added to custom leaderboard\n";
					customVector.push_back(player);
				}
				break;
			}
			case 2: {
				if (!customVector.empty()) {
					cout << customVector.size() << " PLAYERS INPUT" << endl;
					cin.ignore();
					sortStatsMenu(customVector);
				}
				else cout << "Custom Leader Board empty" << endl;
				break;
			}
			default:
				break;
			}
		}

		break;
	}
	default:
		break;
	}
}