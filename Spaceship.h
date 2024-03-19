#ifndef SPACESHIP_H
//GUARDS
#define SPACESHIP_H
#include <string>

class Spaceship {
	friend class Space; // allow Space access
	std::string name; // user created name of spaceship
	int x, y; // x position of spaceship, y position of spaceship
public:
	Spaceship(std::string _name = "ship", int _x = 0, int _y = 0); // default constructor included

	int getPX(); // getter for x position
	int getPY(); // getter for y position
	std::string getName(); // getter for name
}; // end Spaceship

#endif // end file