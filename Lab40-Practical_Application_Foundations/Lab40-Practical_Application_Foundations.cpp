#include <string>

#include<list>
#include<map>
#include<set>
#include<vector>
#include<array>

#include <iostream>
#include <fstream>
using namespace std;

struct Game {

};

class Player {
private:
	array<string, 2> team;
	string name;
	int age;
	int playerNum;
	vector<Game> Games;

public:
	Player() { team = { "NOT", "No Team" }; name = "Nobody"; age = 999; playerNum = 100; }

	void insertGame(Game g) { Games.push_back(g); }



};

int main()
{
	std::cout << "Hello World!\n";
}

