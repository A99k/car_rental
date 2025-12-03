#include "../include/RentManager.h"
#include <json/json.h>
#include <iostream>
#include <fstream>
#include <algorithm>

using namespace std;

/* Helper: Load rent records */
static Json::Value getRentRecords() {
    Json::Value root;
    ifstream file("rents.json");
    file >> root;
    return root;
}

/* Helper: Save rent records */
static void setRentRecords(const Json::Value& root) {
    ofstream out("rents.json");
    out << root;
}

/* Struct to store renter details */
struct Renter {
    string name, phone, address;
};

/*
 * addRentRecord()
 * ----------------
 * Creates a new rent entry with renter details,
 * car number, and start/end date.
 */
void RentManager::addRentRecord() {
    Json::Value records = getRentRecords();
    int id = records.size();

    Renter r;
    string carNum, start, end;

    cout << "--- Rent Details ---\n";

    cout << "Car Number: "; getline(cin, carNum);
    cout << "Renter Name: "; getline(cin, r.name);
    cout << "Phone: "; getline(cin, r.phone);
    cout << "Address: "; getline(cin, r.address);
    cout << "Start Date: "; getline(cin, start);
    cout << "End Date: "; getline(cin, end);

    Json::Value rec;
    rec["id"] = to_string(id);
    rec["car"]["carNumber"] = carNum;
    rec["renter"]["name"] = r.name;
    rec["renter"]["phone"] = r.phone;
    rec["renter"]["address"] = r.address;
    rec["rentStartDate"] = start;
    rec["rentEndDate"] = end;

    records.append(rec);
    setRentRecords(records);

    cout << "Rent Record Added.\n";
}

/*
 * showRentRecords()
 * ------------------
 * Displays renter name, car number and end date.
 */
void RentManager::showRentRecords() {
    Json::Value list = getRentRecords();

    cout << "--- Rent Records ---\n";
    int i = 1;

    for (auto& rec : list) {
        cout << i++ << ". "
             << rec["renter"]["name"].asString() << " | "
             << rec["car"]["carNumber"].asString() << " | "
             << rec["rentEndDate"].asString() << endl;
    }
}

/*
 * changeRentRecords()
 * --------------------
 * Locates a rent entry by ID and updates:
 * - car number
 * - renter info
 * - start/end dates
 */
void RentManager::changeRentRecords() {
    string id;
    cout << "Enter Rent ID: ";
    getline(cin, id);

    Json::Value records = getRentRecords();

    for (auto& rec : records) {
        if (rec["id"].asString() == id) {
            Renter r;
            string carNum, start, end;

            cout << "--- Update Rent ---\n";

            cout << "New Car Number: "; getline(cin, carNum);
            cout << "New Name: "; getline(cin, r.name);
            cout << "New Phone: "; getline(cin, r.phone);
            cout << "New Address: "; getline(cin, r.address);
            cout << "Start Date: "; getline(cin, start);
            cout << "End Date: "; getline(cin, end);

            rec["car"]["carNumber"] = carNum;
            rec["renter"]["name"] = r.name;
            rec["renter"]["phone"] = r.phone;
            rec["renter"]["address"] = r.address;
            rec["rentStartDate"] = start;
            rec["rentEndDate"] = end;

            setRentRecords(records);
            cout << "Updated.\n";
            return;
        }
    }

    cout << "Record Not Found.\n";
}
