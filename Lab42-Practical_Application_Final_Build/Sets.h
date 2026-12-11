// Goat.h

#ifndef STATSSETS_H
#define STATSSETS_H
#include <iostream>
#include<set>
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

class Goat {
private:
    string name;
    int age;
    string color;
public: 
    Goat()                          { name = ""; age = 0; color = ""; }
    // write three more constructors
    Goat(string n)                  { name = n; }
    Goat(string n, int a)           { name = n; age = a; }
    Goat(string n, int a, string c) { name = n; age = a; color = c; }

    // setters and getters
    void set_name(string n)         { name = n; };
    string get_name() const         { return name; };
    void set_age(int a)             { age = a; };
    int get_age() const             { return age; }
    void set_color(string c)        { color = c; }
    string get_color() const        { return color; }

    // write overloaded < operator for the std::list
    bool operator< (const Goat& other) const {
        return name < other.name;
    }
};

#endif