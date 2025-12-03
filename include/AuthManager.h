#ifndef AUTHMANAGER_H
#define AUTHMANAGER_H

#include <string>

using namespace std;

class AuthManager {
public:
    // Authentication functions
    static bool registerUser();
    static bool login();
    static void logout();
    static bool isLoggedIn();
    static string getCurrentUser();
    static string getCurrentRole();
    
    // Password utilities
    static string hashPassword(const string& password);
    static bool verifyPassword(const string& password, const string& hash);
    
    // Role checking
    static bool isAdmin();
    static bool canAccessFunction(int menuOption);
    
private:
    static string currentUser;
    static string currentRole;
    static bool loggedIn;
};

#endif