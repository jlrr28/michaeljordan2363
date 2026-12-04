#include <iostream>
#include <map>
#include <list>
#include <string>
#include <fstream>
using namespace std;

int sum_ascii(string str) {
	int aSum = 0;
	//cout << str << endl;
	for (int i = 0; i < str.length(); i++) {
		//cout << (int)str.at(i) << endl;
		aSum += (int)str.at(i);
	};
	
	return aSum;
}


int main() {
	
	string file = "data.txt";
	
	char a = 'A';
	cout << a << endl;
	cout << (int)a << endl;
	int b = 66;
	cout << b << endl;
	cout << (char)b << endl;
	
	int dataSum = 0;
	ifstream fin;
	fin.open(file);
	string in;
	if (fin.good()) {
		while (fin >> in) {
			//sum_ascii(in);
			//cout << sum_ascii(in) << endl;
			dataSum += sum_ascii(in);
		}
	}
	fin.close();
	cout << dataSum << endl;

	string stringy = "abcde";
	//sum_ascii(stringy);
	cout << "sum of " << stringy << " is:" << sum_ascii(stringy) << endl;
	return 0;
}
/*
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/