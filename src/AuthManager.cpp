#include "../include/AuthManager.h"
#include <json/json.h>
#include <iostream>
#include <fstream>
#include <algorithm>
#include <ctime>

using namespace std;

// Static member initialization
string AuthManager::currentUser = "";
string AuthManager::currentRole = "";
bool AuthManager::loggedIn = false;

/* Helper: Load user records */
static Json::Value getUserRecords() {
    Json::Value root;
    ifstream file("users.json");
    if (file.is_open()) {
        file >> root;
    }
    return root;
}

/* Helper: Save user records */
static void setUserRecords(const Json::Value& root) {
    ofstream out("users.json");
    out << root;
}

/*
 * hashPassword()
 * --------------
 * Simple hash function for password storage.
 * Note: For production, use a proper library like bcrypt or Argon2.
 */
string AuthManager::hashPassword(const string& password) {
    unsigned long hash = 5381;
    for (char c : password) {
        hash = ((hash << 5) + hash) + c;
    }
    return to_string(hash);
}

/*
 * verifyPassword()
 * ----------------
 * Checks if the provided password matches the stored hash.
 */
bool AuthManager::verifyPassword(const string& password, const string& hash) {
    return hashPassword(password) == hash;
}

/*
 * registerUser()
 * --------------
 * Creates a new user account with username, password, and role.
 * Returns true if registration is successful.
 */
bool AuthManager::registerUser() {
    cout << "\n=== USER REGISTRATION ===\n";
    
    string username, password, confirmPass, role;
    
    cout << "Enter username: ";
    getline(cin, username);
    
    if (username.empty()) {
        cout << "Username cannot be empty!\n";
        return false;
    }
    
    // Check if user already exists
    Json::Value users = getUserRecords();
    for (auto& user : users) {
        if (user["username"].asString() == username) {
            cout << "Username already exists!\n";
            return false;
        }
    }
    
    cout << "Enter password: ";
    getline(cin, password);
    
    if (password.length() < 4) {
        cout << "Password must be at least 4 characters!\n";
        return false;
    }
    
    cout << "Confirm password: ";
    getline(cin, confirmPass);
    
    if (password != confirmPass) {
        cout << "Passwords do not match!\n";
        return false;
    }
    
    cout << "Enter role (admin/user): ";
    getline(cin, role);
    transform(role.begin(), role.end(), role.begin(), ::tolower);
    
    if (role != "admin" && role != "user") {
        cout << "Invalid role! Must be 'admin' or 'user'.\n";
        return false;
    }
    
    // Create new user
    Json::Value newUser;
    newUser["id"] = to_string(users.size());
    newUser["username"] = username;
    newUser["password"] = hashPassword(password);
    newUser["role"] = role;
    newUser["createdAt"] = to_string(time(0));
    
    users.append(newUser);
    setUserRecords(users);
    
    cout << "Registration successful! You can now login.\n";
    return true;
}

/*
 * login()
 * -------
 * Authenticates a user with username and password.
 * Returns true if login is successful.
 */
bool AuthManager::login() {
    cout << "\n=== USER LOGIN ===\n";
    
    string username, password;
    
    cout << "Username: ";
    getline(cin, username);
    
    cout << "Password: ";
    getline(cin, password);
    
    Json::Value users = getUserRecords();
    
    for (auto& user : users) {
        if (user["username"].asString() == username) {
            if (verifyPassword(password, user["password"].asString())) {
                currentUser = username;
                currentRole = user["role"].asString();
                loggedIn = true;
                
                cout << "\nLogin successful! Welcome, " << currentUser << " (" << currentRole << ")\n";
                return true;
            } else {
                cout << "Invalid password!\n";
                return false;
            }
        }
    }
    
    cout << "User not found!\n";
    return false;
}

/*
 * logout()
 * --------
 * Logs out the current user.
 */
void AuthManager::logout() {
    if (loggedIn) {
        cout << "Logging out " << currentUser << "...\n";
        currentUser = "";
        currentRole = "";
        loggedIn = false;
        cout << "Logged out successfully!\n";
    }
}

/*
 * isLoggedIn()
 * ------------
 * Returns true if a user is currently logged in.
 */
bool AuthManager::isLoggedIn() {
    return loggedIn;
}

/*
 * getCurrentUser()
 * ----------------
 * Returns the username of the currently logged-in user.
 */
string AuthManager::getCurrentUser() {
    return currentUser;
}

/*
 * getCurrentRole()
 * ----------------
 * Returns the role of the currently logged-in user.
 */
string AuthManager::getCurrentRole() {
    return currentRole;
}

/*
 * isAdmin()
 * ---------
 * Checks if the current user has admin privileges.
 */
bool AuthManager::isAdmin() {
    return loggedIn && currentRole == "admin";
}

/*
 * canAccessFunction()
 * -------------------
 * Checks if the current user can access a specific menu option.
 * Admin users can access all functions.
 * Regular users have limited access.
 */
bool AuthManager::canAccessFunction(int menuOption) {
    if (!loggedIn) {
        return false;
    }
    
    // Admin can access everything
    if (currentRole == "admin") {
        return true;
    }
    
    // Regular users can only:
    // 1. Check cars
    // 5. Show all cars
    // 6. Rent a car
    // 8. Show rent records
    switch (menuOption) {
        case 1:  // Car Enquiry
        case 5:  // Show All Cars
        case 6:  // Rent a Car
        case 8:  // Show Rent Records
            return true;
        default:
            return false;
    }
}   