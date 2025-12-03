#include "../include/CarManager.h"
#include "../include/utils.h"
#include <string>
#include <json/json.h>
#include <iostream>
#include <fstream>
#include <algorithm>

using namespace std;

/* ---------------------------------------------------------------------
 * getCarRecords()
 * ----------------
 * A helper function (file-scope only) that loads all cars from cars.json.
 * Returns a Json::Value array containing all car records.
 * --------------------------------------------------------------------*/
static Json::Value getCarRecords() {
    Json::Value root;
    ifstream file("cars.json");
    file >> root;
    return root;
}

/* ---------------------------------------------------------------------
 * setCarRecords()
 * ----------------
 * Writes the entire car list back to cars.json.
 * Ensures changes are persisted.
 * --------------------------------------------------------------------*/
static void setCarRecords(const Json::Value& root) {
    ofstream out("cars.json");
    out << root;
}

/*
 * checkCar()
 * -----------
 * Asks for a car name, converts it to lowercase,
 * and searches the JSON list for a matching entry.
 * Prints details if found.
 */
void CarManager::checkCar() {
    cout << "--- Check Car ---" << endl;

    string str = getName();
    transform(str.begin(), str.end(), str.begin(), ::tolower);

    Json::Value list = getCarRecords();

    for (auto& car : list) {
        string name = car["name"].asString();
        string lowerName = name;
        transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);

        if (lowerName == str) {
            cout << "Car Name: " << name << endl;
            cout << "Car Number: " << car["carNumber"].asString() << endl;
            cout << "Model: " << car["model"].asString() << endl;
            cout << "Rent Price: " << car["rentPrice"].asString() << endl;
            return;
        }
    }

    cout << "Record Not Found." << endl;
}

/*
 * addCar()
 * ---------
 * Adds a new car to the JSON list.
 * Automatically assigns:
 *   - id
 *   - carNumber
 */
void CarManager::addCar() {
    Json::Value records = getCarRecords();
    int count = records.size();

    string name, model, price;

    cout << "--- Provide Car Details ---\n";
    cout << "Car Name: "; getline(cin, name);
    cout << "Car Model: "; getline(cin, model);
    cout << "Rent Price: "; getline(cin, price);

    Json::Value car;
    car["id"] = to_string(count);
    car["name"] = name;
    car["carNumber"] = "C100" + to_string(count);
    car["model"] = model;
    car["rentPrice"] = price;

    records.append(car);
    setCarRecords(records);

    cout << name << " added successfully.\n";
}

/*
 * updateCar()
 * ------------
 * Finds a car by name and updates its:
 *   - name
 *   - model
 *   - rent price
 */
void CarManager::updateCar() {
    cout << "--- Update Car ---" << endl;

    string name = getName();
    transform(name.begin(), name.end(), name.begin(), ::tolower);

    Json::Value records = getCarRecords();
    bool found = false;

    for (auto& car : records) {
        string carName = car["name"].asString();
        string lower = carName;
        transform(lower.begin(), lower.end(), lower.begin(), ::tolower);

        if (lower == name) {

            // Temporary variables to hold input
            string newName, newModel, newRentPrice;

            cout << "New Name: ";
            getline(cin, newName);

            cout << "New Model: ";
            getline(cin, newModel);

            cout << "New Rent Price: ";
            getline(cin, newRentPrice);

            // Assign back to JSON
            car["name"] = newName;
            car["model"] = newModel;
            car["rentPrice"] = newRentPrice;

            found = true;
            break;
        }
    }

    if (found) {
        setCarRecords(records);
        cout << "Record Updated.\n";
    } else {
        cout << "Record Not Found.\n";
    }
}
/*
 * removeCar()
 * ------------
 * Removes a car from the JSON file using carNumber.
 */
void CarManager::removeCar() {
    string num;
    cout << "Car Number to remove: ";
    getline(cin, num);

    transform(num.begin(), num.end(), num.begin(), ::tolower);

    Json::Value records = getCarRecords();
    Json::Value updated;

    bool exists = false;

    for (auto& car : records) {
        string cnum = car["carNumber"].asString();
        transform(cnum.begin(), cnum.end(), cnum.begin(), ::tolower);

        if (cnum == num)
            exists = true;
        else
            updated.append(car);
    }

    if (exists) {
        setCarRecords(updated);
        cout << "Car Removed.\n";
    } else {
        cout << "Car not found.\n";
    }
}

/*
 * showCars()
 * -----------
 * Prints a formatted list of cars.
 */
void CarManager::showCars() {
    cout << "--- List of Cars ---\n";

    Json::Value list = getCarRecords();
    int idx = 1;

    for (auto& car : list) {
        cout << idx++ << ". "
             << car["name"].asString() << " | "
             << car["carNumber"].asString() << " | "
             << car["model"].asString() << " | $"
             << car["rentPrice"].asString() << endl;
    }
}
