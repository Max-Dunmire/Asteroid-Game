// Asteroid Game.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include "Space.h"
#include "Spaceship.h"
#include <chrono>       // for wait in while loop
#include <iostream>     // outputting and inputting
#include <string>       // name
#include <thread>       // for wait function - needs this_thread
#include <vector>       // asteroids vector
#include <cstdlib>      // random number generator
#include <ctime>        // for seeding the random number generator
#include <windows.h>    // needed for winuser.h
#include <winuser.h>    // for GetKeyState - needed for detecting key presses

// Below is the function prototype for the forever loop that will detect key presses
// This function object will be passed into a new thread so the program can simultaneously detect key
// presses and run the simulation contianing the wait statement
void keyPressDetection(Space & s);

int main() {

    std::srand(time(0)); // seeds based on current time
    // inputting difficulty
    int difficulty;
    std::cout << "Enter difficulty level (1, 2, or 3): ";
    std::cin >> difficulty;
    std::cout << std::endl;

    // inputting size
    int rows, cols;
    std::cout << "Enter map rows and columns, seperated by a space: ";
    std::cin >> rows >> cols;
    std::cout << std::endl;

    // create spaceship
    // name ship
    std::string name;
    std::cout << "Enter the name of your ship: ";
    std::cin >> name;
    std::cout << std::endl;

    Spaceship playerShip(name, int(cols/2), (rows-1) ); // create spaceship with starting position at middle bottom of map

    Space mySpace(playerShip, rows, cols); // create map

    // will continually check for key presses while the game loop runs
    //std::thread thread_keyPresses(keyPressDetection, mySpace);

    // start game
    while ( !(mySpace.gameOVER()) ) { // while game not over
        
        bool randNum = int( ( rand() % ( 5 - difficulty ) / ( 4 - difficulty ) ) ); // will be true 25% of the time
        if (randNum) {
            int randX = rand() % cols; // generates random x for asteroid
            int randSize = (rand() % (3 + difficulty)) + 1; // generates random size for asteroid
            mySpace.addAsteroid(randX, -3, randSize);
        }

        mySpace.update(); // move forward one frame
        mySpace.printSpace(); // print current board

        std::chrono::milliseconds dura(500);
        std::this_thread::sleep_for(dura);
    } // end while

    std::cout << "OH NO! Your spaceship, " << playerShip.getName() << ", has hit an asteroid! " << std::endl;
    std::cout << "GAME OVER!" << std::endl;

} // end main

void keyPressDetection(Space & s) {

    if (GetAsyncKeyState('A') & 0x8000) { // Check for pressing Left
        s.left();
    }
    if (GetAsyncKeyState('D') & 0x8000) { // Check for pressing Right
        s.right();
    }
    if (GetAsyncKeyState('W') & 0x8000) { // Check for pressing Up
        s.up();
    }
    if (GetAsyncKeyState('S') & 0x8000) { // Check for pressing Down
        s.down();
    }
} // end keyPressDetection

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
