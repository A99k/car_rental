#include "../include/utils.h"
#include "../include/AuthManager.h"
#include <iostream>
#include <limits>
#include <algorithm>

using namespace std;

/*
 * getName()
 * ----------
 * Prompts the user for a car name.
 * Ensures that the string is not empty.
 */
string getName() {
    string str;
    cout << "Enter Car's Name: ";
    getline(cin, str);

    if (str == "") {
        cout << "Enter a name!" << endl;
        return getName();
    }
    return str;
}

/*
 * carOptions()
 * -------------
 * Displays the main menu for the Car Rental System.
 * Menu items are shown based on user role.
 * Returns an integer representing the selected option.
 */
int carOptions() {
    cout << "\n=== MAIN MENU ===\n";
    
    // Options available to all users
    cout << "1. Car Enquiry\n";
    
    // Admin-only options
    if (AuthManager::isAdmin()) {
        cout << "2. New Car\n";
        cout << "3. Modify Car\n";
        cout << "4. Remove Car\n";
    }
    
    cout << "5. Show All Cars\n";
    cout << "6. Rent a Car\n";
    
    // Admin-only option
    if (AuthManager::isAdmin()) {
        cout << "7. Change Rent Records\n";
    }
    
    cout << "8. Show Rent Records\n";
    cout << "9. Logout\n";
    cout << "0. Exit\n";
    cout << "--- Choose an option ---\n";
    cout << "Enter option: ";

    int selectedOption;
    cin >> selectedOption;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    
    return selectedOption;
}