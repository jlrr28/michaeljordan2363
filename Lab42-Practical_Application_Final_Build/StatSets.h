// StatsSets.h

#ifndef NBASTATSSETS_H
#define NBASTATSSETS_H
#include <iostream>
using namespace std;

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



#endif