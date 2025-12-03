#ifndef UTILS_H
#define UTILS_H

#include <string>

/*
 * Utils.h
 * --------
 * This file declares general helper functions used across the project.
 * Includes:
 * - carOptions() → shows menu and gets user's option
 * - getName()    → safely asks for a car name
 */

// Shows the main menu and returns the selected option
int carOptions();

// Reads and validates a non-empty car name from user input
std::string getName();

#endif
