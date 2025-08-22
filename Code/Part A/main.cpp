#include <iostream>
#include <string>
#include <vector>
#include <list>

using namespace std;

class StolenVehicleDatabase {
private:
    static const int TABLE_SIZE = 50;
    vector<list<string>> hashTable;

    // Simple hash function
    int hashFunction(const string& vehicleId) {
        int hash = 0;
        for (char c : vehicleId) {
            hash += c;
        }
        return hash % TABLE_SIZE;
    }

public:
    StolenVehicleDatabase() : hashTable(TABLE_SIZE) {}

    // Add a stolen vehicle ID - O(1) average time
    void addVehicle(const string& vehicleId) {
        int index = hashFunction(vehicleId);
        hashTable[index].push_back(vehicleId);
        cout << "Added: " << vehicleId << " at index " << index << endl;
    }

    // Check if vehicle is stolen - O(1) average time
    bool isStolen(const string& vehicleId) {
        int index = hashFunction(vehicleId);
        for (const string& id : hashTable[index]) {
            if (id == vehicleId) {
                return true;
            }
        }
        return false;
    }

    // Analysis functions for report
    // void displayCollisionAnalysis() {
    //     cout << "\n=== COLLISION POLICY ANALYSIS ===" << endl;
    //     cout << "Collision Resolution: SEPARATE CHAINING" << endl;
    //     cout << "Data Structure: vector<list<string>> hashTable" << endl;
    //     cout << "Table Size: " << TABLE_SIZE << endl;
        
    //     int totalVehicles = 0;
    //     int occupiedSlots = 0;
    //     int maxChainLength = 0;
    //     int totalCollisions = 0;
        
    //     for (int i = 0; i < TABLE_SIZE; i++) {
    //         int chainLength = hashTable[i].size();
    //         if (chainLength > 0) {
    //             occupiedSlots++;
    //             totalVehicles += chainLength;
    //             if (chainLength > 1) {
    //                 totalCollisions += (chainLength - 1);
    //             }
    //             maxChainLength = max(maxChainLength, chainLength);
    //         }
    //     }
        
    //     double loadFactor = (double)totalVehicles / TABLE_SIZE;
        
    //     cout << "Total vehicles (N): " << totalVehicles << endl;
    //     cout << "Load Factor (λ = N/TABLE_SIZE): " << loadFactor << endl;
    //     cout << "Occupied slots: " << occupiedSlots << "/" << TABLE_SIZE << endl;
    //     cout << "Maximum chain length: " << maxChainLength << endl;
    //     cout << "Total collisions occurred: " << totalCollisions << endl;
        
    //     cout << "\nWHERE SEPARATE CHAINING IS AT PLAY:" << endl;
    //     cout << "Each hashTable[i] is a linked list (std::list)" << endl;
    //     cout << "When collision occurs, new vehicle is added to the list" << endl;
    //     cout << "Lookup searches through the chain at hashTable[index]" << endl;
    //     cout << "====================================" << endl;
    // }
    
    void displayChainContents() {
        cout << "\n=== CHAIN CONTENTS (Showing Collisions) ===" << endl;
        for (int i = 0; i < TABLE_SIZE; i++) {
            if (!hashTable[i].empty()) {
                cout << "Index " << i << " [Chain length: " << hashTable[i].size() << "]: ";
                for (const string& id : hashTable[i]) {
                    cout << id << " -> ";
                }
                cout << "NULL" << endl;
            }
        }
        cout << "===========================================" << endl;
    }
};

int main() {
    StolenVehicleDatabase db;
    
    // Adding sample data of vehicle ids in the database
    db.addVehicle("LHR4521");
    db.addVehicle("KHI8729");
    db.addVehicle("ISB3345");
    db.addVehicle("PEW6912");
    db.addVehicle("RWP2087");
    db.addVehicle("FSD7651");
    db.addVehicle("MULT4430");
    db.addVehicle("GUJ9814");
    db.addVehicle("HYD6297");
    db.addVehicle("SKT1158");
    db.addVehicle("QTA5732");
    db.addVehicle("BWP8824");
    db.addVehicle("SWL4469");
    db.addVehicle("ATD3190");
    db.addVehicle("MZD7025");
    db.addVehicle("DER5143");
    db.addVehicle("SUK2479");
    db.addVehicle("CHT9301");
    db.addVehicle("MIR6857");
    db.addVehicle("SIB4580");

    cout << "\nTesting lookups:" << endl;
    cout << "LHR4521: " << (db.isStolen("LHR4521") ? "STOLEN" : "NOT STOLEN") << endl;
    cout << "LHR4522: " << (db.isStolen("LHR4522") ? "STOLEN" : "NOT STOLEN") << endl;
    
    // Display analysis for report
    // db.displayCollisionAnalysis();
    db.displayChainContents();

    return 0;
}