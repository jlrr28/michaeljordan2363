#include <iostream>
#include <map>
#include <list>
#include <string>
#include <fstream>
using namespace std;

int gen_hash_index(string str) {
	int aSum = 0;
	//cout << str << endl;
	for (int i = 0; i < str.length(); i++) {
		//cout << (int)str.at(i) << endl;
		aSum += (int)str.at(i);
	};
	
	return aSum;
}

const int HOWMANYTOPRINT = 100;

int main() {
	
	string file = "data.txt";
	
	map <int, list<string>> hashTable;

	int numOfData = 0;
	ifstream fin;
	fin.open(file);
	string in;
	if (fin.good()) {
		while (fin >> in) {
			hashTable[gen_hash_index(in)].push_front(in);
			numOfData++;
		}
	}
	fin.close();
	cout << numOfData << " PIECES OF DATA ENTERED" << endl;



	cout << HOWMANYTOPRINT << " pieces of data to be printed " << endl;
	auto pair = hashTable.begin();
	for (int i = 0; i < HOWMANYTOPRINT; i++, pair++) {
		cout << "Key" << pair->first << " || Value:";
		auto value = pair->second.begin();
		for (int x = 0; x < pair->second.size(); x++, value++) {
			cout << *value << endl;
		}
		//pair++;
		
	}


	/* PRINT EVERYTHING
	for (auto pair : hashTable) {
		cout << "Key:" << pair.first << " || Value:";
		for (auto value : hashTable.at(pair.first)) {
			cout << value << endl;
		}
	}*/

	return 0;
}
/*
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/