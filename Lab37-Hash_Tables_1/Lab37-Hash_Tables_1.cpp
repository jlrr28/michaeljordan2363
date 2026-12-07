#include <iostream>
#include <map>
#include <list>
#include <string>
#include <fstream>
using namespace std;

const int HOWMANYTOPRINT = 100;

int gen_hash_index(string str);

int print9Column(list<string> p);

void printAllKeys(map <int, list<string>> hashT);

int countDataInKey(list<string> p);

int main_menu();

void printHash(map <int, list<string>> hashT);

void searchKey(map <int, list<string>> hashT);

void addKey(map <int, list<string>>& hashT);

void removeKey(map <int, list<string>>& hashT);

void modifyKey(map <int, list<string>>& hashT);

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

	int input = 0;
	while (input != 7) {
		input = main_menu();

		switch (input) {
		case 1: {//print first 100
			printHash(hashTable);
			break;
		case 2: {//search
			searchKey(hashTable);
			break;
		}
		case 3: {//add
			addKey(hashTable);
			break;
		}
		case 4: {//remove
			removeKey(hashTable);
			break;

		}
		case 5: {//modify
			modifyKey(hashTable);
			break;
		}
		case 6: {
			printAllKeys(hashTable);
			break;
		}
		default: break;
		}
		}

	}

	cout << "bye" << endl;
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

int print9Column(list<string> p) {
	int x = 0;
	int j = 0;
	for (auto value : p) {
		cout << value << " | ";
		j++; x++;
		if ((j % 9) == 0) { j = 0, cout << "\n"; }
	}
	cout << endl;
	return x;
}

void printAllKeys(map <int, list<string>> hashT) {
	int j = 0;
	cout << "|| EXISTING KEYS ||" << endl;
	for (auto pair : hashT) {
		cout << pair.first << " | ";
		j++;
		if ((j % 10) == 0) cout << endl;
	}
	cout << endl;
}

int countDataInKey(list<string> p) {
	int x = 0;
	for (auto value : p) x++;
	return x;
}

int main_menu() {
	int in = 0;
	cout << endl;
	cout << "Records BST" << endl;
	cout << "[1] Display first 100" << endl << "[2] Search Key" << endl;
	cout << "[3] Add Key" << endl << "[4] Remove a Key" << endl;
	cout << "[5] Modify a Key" << endl << "[6] Show all Keys" << endl;
	cout << "[7] Quit" << endl;

	while (in < 1 || in > 7) {
		cout << "choice -->";
		cin >> in;
		if (in < 1 || in > 7)
			cout << "Invalid input\n" << endl;
	}

	return in;
};

void printHash(map <int, list<string>> hashT) {
	cout << HOWMANYTOPRINT << " pieces of data to be printed " << endl;
	int x = 0;
	int j = 0;
	for (auto pair : hashT) {
		cout << "Key: " << pair.first << endl;
		x += print9Column(hashT.at(pair.first));
		if (x == HOWMANYTOPRINT) break;
	}
}

void searchKey(map <int, list<string>> hashT) {
	int search = 0;
	cout << "enter Key to search" << endl;
	cin >> search;
	auto it = hashT.find(search);

	if (it != hashT.end()) {
		cout << "Found key " << search << " , outputting contents." << endl;
		int x = 0;
		x += print9Column(hashT.at(search));
		cout << x << " pieces of data in key " << search << endl;
	}
	else
		cout << "Key " << search << " not found." << endl;
};

void addKey(map <int, list<string>>& hashT) {

	printAllKeys(hashT);

	int newKey = 0;
	cout << endl << "enter a new key" << endl;
	cin >> newKey;

	auto it = hashT.find(newKey);
	if (it != hashT.end())
		cout << "Key " << newKey << " already exists" << endl;
	else {
		cout << "Adding key " << newKey << " into table." << endl;
		hashT.insert({ newKey, {} });
	}
}

void removeKey(map <int, list<string>>& hashT) {

	printAllKeys(hashT);

	int newKey = 0;
	cout << endl << "enter a key to delete" << endl;
	cin >> newKey;
	auto it = hashT.find(newKey);

	if (it != hashT.end()) {
		cout << "Removing key " << newKey << " and it's " << countDataInKey(hashT.at(newKey))
			<< " pieces of data from table ." << endl;
		hashT.erase(newKey);
	}
	else
		cout << "Key " << newKey << " not found" << endl;
}

void modifyKey(map <int, list<string>>& hashT) {

	printAllKeys(hashT);

	int search = 0;
	cout << "enter Key to modify" << endl;
	cin >> search;
	auto it = hashT.find(search);

	if (it != hashT.end()) {
		//Since data is entered based on the key that is generated from the piece of data,
		// I don't think it's a good idea to skip that step, since that ivalidates the point of
		// a hash table. So I will only put in delete operations and not insertion operations.
		list<string>& keyList = hashT.at(search);
		int x = print9Column(keyList);

		cout << "Key: " << search << " has " << x <<
			" pieces of data, how would you like to modify it?: " << endl;
		cout << "[1] PopFront\n" << "[2] PopBack\n";
		cout << "[3] Delete Data\n" << "[4] Clear\n";

		int in = 0;
		while (in < 1 || in > 4) {
			cout << "choice -->";
			cin >> in;
			if (in < 1 || in > 4)
				cout << "Invalid input\n" << endl;
		}

		switch (in) {
		case 1: {//popFront
			cout << "Deleting " << keyList.front() << " from key " << search << endl;
			keyList.pop_front();
			break;
		case 2: {//popBack
			cout << "Deleting " << keyList.back() << " from key " << search << endl;
			keyList.pop_back();
			break;
		}
		case 3: {//delete
			cin.ignore();
			string deleteData;
			cout << "Enter piece of data to delete: ";
			getline(cin, deleteData);
			//auto it = keylist.
			keyList.remove(deleteData);
			break;
		}
		case 4: {//clear
			cout << x << " pieces of data cleared from key " << search << endl;
			keyList.clear();
			break;
		}
		default: break;

		}
		}

	}
	else
		cout << "Key " << search << " not found." << endl;
}
