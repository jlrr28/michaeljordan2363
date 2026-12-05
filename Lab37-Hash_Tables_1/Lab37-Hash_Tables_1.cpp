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


int main_menu() {
	int in = 0;
	cout << endl;
	cout << "Records BST" << endl;
	cout << "[1] Insert Node" << endl << "[2] Search Node" << endl;
	cout << "[3] Delete Node" << endl << "[4] Modify Records" << endl;
	cout << "[5] Display Tree" << endl << "[6] Quit" << endl;

	while (in < 1 || in > 6) {
		cout << "choice -->";
		cin >> in;
		if (in < 1 || in > 6)
			cout << "Invalid input\n" << endl;
	}

	return in;
};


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
	int x = 0;
	for (auto pair : hashTable) {
		cout << "Key:" << pair.first << " || Value:";
		for (auto value : hashTable.at(pair.first)) {
			cout << value << endl;
			x++;
			cout << x << endl;
		}
		if (x == HOWMANYTOPRINT) break;
	}

    int input = 0;
	while (input != 6) {

		input = main_menu();

		switch (input) {
		case 1: {

			break;
		case 2: {

			break;
		}
		case 3: {//delete node

			break;

		}
		case 4: {//modify node

			break;

		}
		case 5://display tree

			break;

		default: break;
		}
		}

	}

	return 0;
}
/*
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/

	int gen_hash_index(string str) {
		int aSum = 0;
		//cout << str << endl;
		for (int i = 0; i < str.length(); i++) {
			//cout << (int)str.at(i) << endl;
			aSum += (int)str.at(i);
		};

		return aSum;
	}
