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

/**/const int GAMESMEASURED = 10;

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

#endif