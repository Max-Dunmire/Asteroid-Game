#include "Space.h"

Space::Space(Spaceship& temp, int _row, int _col) : row(_row), col(_col) { myShip = &temp; } // constructor initializer list, pointer myShip given address of user created ship in main, due to it being passed by refrence into the constructor

Space::~Space() { // deconstructor
    // will delete only the asteroids currently on screen due to the update() method deleting offscreen asteroids
    for (auto asteroid : asteroids) { // for every asteroid pointer in asteroids
        std::cout << "Destructor called\n";
        delete asteroid; // delete whats at the end of the pointer
        asteroid = NULL; // assign the pointer to NULL (will disappear anyways because program ends)
    }
}

bool Space::onAsteroid(int x, int y) {
    for (auto asteroid : asteroids) { // for every asteroid
        if (((x >= asteroid->x) && (x < (asteroid->x + asteroid->size))) &&
            ((y >= asteroid->y) && (y < asteroid->y + asteroid->size)))
            // if the x and y value given are in range of the asteroids size:
            return true;
    }
    return false; // otherwise must be a open spot
}

bool Space::onSpaceship(int x, int y) { // does x and y given match x and y of spaceship?
    if ((x == myShip->x) && (y == myShip->y)) {
        return true; // yes
    }
    return false; // no
}

bool Space::gameOVER() {
    for (auto asteroid : asteroids) {
        if (((myShip->x >= asteroid->x) && (myShip->x < (asteroid->x + asteroid->size))) &&
            ((myShip->y >= asteroid->y) && (myShip->y < asteroid->y + asteroid->size)))
            return true; // spaceship hit an asteroid
    } // end for loop
    return false; // game goes on
}

bool Space::addAsteroid(int pX, int pY, int size) { // arguments to be given to asteroid
    Asteroid* aPtr = new Asteroid(pX, pY, size); // dynamically created asteroid
    asteroids.push_back(aPtr); // push the pointer on the list
    return true; // successful
}

bool Space::update() {
    for (auto asteroid = asteroids.begin(); asteroid != asteroids.end(); asteroid++) {
        ((*asteroid)->y)++; // make it go down
    }
    if ((asteroids.at(0))->y >= row) {
        delete asteroids.at(0); // delete the asteroid object
        asteroids.at(0) = NULL; // set the pointer at location zero to NULL
        asteroids.erase(0); // delete the first asteroid object
    }

    return true; // successful
}

void Space::printSpace() {
    for (int i = 0; i < row; i++) { // y value
        for (int j = 0; j < col; j++) { // x value
            if (onAsteroid(j, i)) // if on asteroid
                std::cout << "X "; // X is asteroid
            else if (onSpaceship(j, i)) // if on spaceship
                std::cout << "A "; // A is spaceship
            else
                std::cout << ". "; // empty space is .
        }
        std::cout << std::endl; // end of row
    }
    std::cout << std::endl; // end of map
}

void Space::left() { myShip->x--; } // left

void Space::right() { myShip->x++; } // right

void Space::up() { myShip->y--; } // up

void Space::down() { myShip->y++; } // down