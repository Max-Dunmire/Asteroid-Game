#ifndef SPACE_H
//GUARDS
#define SPACE_H

#include "Spaceship.h" // include Spaceship class
#include "Asteroid.h" // include Asteroid class
#include <vector>
#include <iostream>

class Space {
	int row, col; // size of rows of map, size of cols of map
	std::vector<Asteroid*> asteroids; // vector of Asteroid pointers named asteroids
	Spaceship* myShip; // pointer to a spaceship, will later be assigned user created spaceship (so its not a copy)

public:
	Space(Spaceship& temp, int _row = 20, int _col = 20); // requires a spaceship

	~Space(); // will delete dynamically created asteroids in asteroids vector

	bool onAsteroid(int x, int y); // returns true if in bounds of asteroid position, taking account of asteroid size

	bool onSpaceship(int x, int y); // returns true if on spaceship

	bool gameOVER();

	bool addAsteroid(int pX = 0, int pY = 0, int size = 1); // dynamically creates an asteroid and adds pointer to back of asteroids vector

	bool update(); // moves all pieces correspondingly

	void printSpace(); // outputs to consol current map

	void left(); // move spaceship left

	void right(); // move spaceship right

	void up(); // move spaceship up

	void down(); // move spaceship down

}; // end Space

#endif // end file
