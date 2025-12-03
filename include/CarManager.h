#ifndef CAR_MANAGER_H
#define CAR_MANAGER_H

#include <string>

/*
 * CarManager.h
 * --------------
 * Contains declarations for all car-related operations:
 * - checkCar()     → search and display car by name
 * - addCar()       → add a new car to JSON file
 * - updateCar()    → update existing car information
 * - removeCar()    → delete a car from the JSON list
 * - showCars()     → display all car records
 */

namespace CarManager {

void checkCar();
void addCar();
void updateCar();
void removeCar();
void showCars();

}

#endif
