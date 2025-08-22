#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <list>
#include <iomanip>

using namespace std;

class StolenVehicleDatabase {
private:
    static const int TABLE_SIZE = 20;
    vector<list<string>> hashTable;

    int hashFunction(const string& vehicleId) {
        int hash = 0;
        for (char c : vehicleId) {
            hash += c;
        }
        return hash % TABLE_SIZE;
    }

public:
    StolenVehicleDatabase() : hashTable(TABLE_SIZE) {}

    void addVehicle(const string& vehicleId) {
        int index = hashFunction(vehicleId);
        hashTable[index].push_back(vehicleId);
    }

    bool isStolen(const string& vehicleId) {
        int index = hashFunction(vehicleId);
        for (const string& id : hashTable[index]) {
            if (id == vehicleId) {
                return true;
            }
        }
        return false;
    }
};

void testWithVehicleCount(int vehicleCount) {
    StolenVehicleDatabase db;
    
    // Generate and add vehicles
    for (int i = 0; i < vehicleCount; i++) {
        string vehicleId = "VEH" + to_string(1000 + i);
        db.addVehicle(vehicleId);
    }
    
    // Test lookup for existing vehicle (first one)
    string testVehicle = "VEH1000";
    auto start = chrono::high_resolution_clock::now();
    bool found = db.isStolen(testVehicle);
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::nanoseconds>(end - start).count();
    
    cout << "Vehicles: " << setw(3) << vehicleCount 
         << " | Load Factor: " << fixed << setprecision(1) << (double)vehicleCount / 20
         << " | Lookup Time: " << setw(6) << duration << " ns"
         << " | Found: " << (found ? "YES" : "NO") << endl;
}

int main() {
    cout << "Hash Table Performance Test Results" << endl;
    cout << "===================================" << endl;
    
    vector<int> vehicleCounts = {60, 80, 100, 150, 200, 300, 400, 500};
    
    for (int count : vehicleCounts) {
        testWithVehicleCount(count);
    }
    
    return 0;
}
