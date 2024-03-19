#ifndef ASTEROID_H
// GUARDS
#define ASTEROID_H


class Asteroid {
	friend class Space; // Allow space access

	int x, y, size; // x position of asteroid, y position of asteroid, size of asteroid (asteroids will always be square)

public:
	Asteroid(int _x = 0, int _y = 0, int _size = 1); // default constructor included
}; // end Asteroid

#endif // end file