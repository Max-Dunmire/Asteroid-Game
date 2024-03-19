#include "Spaceship.h"


Spaceship::Spaceship(std::string _name, int _x, int _y) : name(_name), x(_x), y(_y) {} // constructor initializer list

int Spaceship::getPX() { return x; } // gets x value
int Spaceship::getPY() { return y; } // gets y value
std::string Spaceship::getName() { return name;  } // gets name