#include <iostream>
#include <map>
#include <string>

using namespace std;

int sum_ascii(string str) {
	int aSum = 0;
	cout << str << endl;
	for (int i = 0; i < str.length(); i++) {
		
		cout << str.at(i) << endl;
	
	};
	
	return aSum;
}


int main() {
	char a = 'A';
	cout << a << endl;
	cout << (int)a << endl;
	int b = 66;
	cout << b << endl;
	cout << (char)b << endl;
	return 0;
	
	string stringy = "abcde";
	sum_ascii(stringy);

}
/*
These targets are present in the dataset and can be used for testing:
536B9DFC93AF
1DA9D64D02A0
666D109AA22E
E1D2665B21EA
*/