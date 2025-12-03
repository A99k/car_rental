#include <iostream>
#include "../include/utils.h"
#include "../include/CarManager.h"
#include "../include/RentManager.h"
#include "../include/AuthManager.h"

using namespace std;

/*
 * showAuthMenu()
 * --------------
 * Displays the authentication menu.
 */
int showAuthMenu() {
    cout << "\n=== AUTHENTICATION MENU ===\n";
    cout << "1. Login\n";
    cout << "2. Register\n";
    cout << "0. Exit\n";
    cout << "Select option: ";
    
    int option;
    cin >> option;
    cin.ignore();
    return option;
}

/*
 * actions()
 * ----------
 * Calls the correct operation based on menu selection.
 * Now includes authentication checks.
 */
void actions(int option) {
    // Check if user is logged in
    if (!AuthManager::isLoggedIn()) {
        cout << "Please login first!\n";
        return;
    }
    
    // Check if user has permission for this action
    if (!AuthManager::canAccessFunction(option)) {
        cout << "Access denied! You don't have permission for this action.\n";
        cout << "Contact an administrator for access.\n";
        return;
    }
    
    switch (option) {
        case 1: CarManager::checkCar(); break;
        case 2: CarManager::addCar(); break;
        case 3: CarManager::updateCar(); break;
        case 4: CarManager::removeCar(); break;
        case 5: CarManager::showCars(); break;
        case 6: RentManager::addRentRecord(); break;
        case 7: RentManager::changeRentRecords(); break;
        case 8: RentManager::showRentRecords(); break;
    }
}

/*
 * main()
 * -------
 * Entry point of the Car Rental System with authentication.
 */
int main() {
    cout << "*** CAR RENTAL SYSTEM ***\n";
    cout << "*** WELCOME ***\n";
    
    // Authentication loop
    while (!AuthManager::isLoggedIn()) {
        int authOption = showAuthMenu();
        
        if (authOption == 0) {
            cout << "Goodbye!\n";
            return 0;
        } else if (authOption == 1) {
            AuthManager::login();
        } else if (authOption == 2) {
            AuthManager::registerUser();
        } else {
            cout << "Invalid option!\n";
        }
    }
    
    // Main application loop
    string cont;
    while (true) {
        cout << "\n--- Logged in as: " << AuthManager::getCurrentUser() 
             << " (" << AuthManager::getCurrentRole() << ") ---\n";
        
        int option = carOptions();
        
        if (option == 0) {
            AuthManager::logout();
            break;
        } else if (option == 9) {
            // Hidden option for logout
            AuthManager::logout();
            break;
        }

        actions(option);

        cout << "\nContinue? (y/n): ";
        cin >> cont;
        cin.ignore();
        if (cont != "y" && cont != "Y") {
            AuthManager::logout();
            break;
        }
    }

    cout << "Goodbye!\n";
    return 0;
}