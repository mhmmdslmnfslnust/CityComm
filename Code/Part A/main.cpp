#include <iostream>
#include <string>
#include <vector>
#include <chrono>
#include <list>

using namespace std;

class StolenVehicleDatabase {
private:
    static const int TABLE_SIZE = 20; // In this case, using a fixed table size that will be based on the expected number of vehicles, we want load factor to be 1 ideally
    vector<list<string>> hashTable;  // Separate chaining hash table, vector of linked lists of strings

    int hashFunction(const string& vehicleId) { // A simple hash function
        int hash = 0; // Initialize hash value
        for (char c : vehicleId) { // Iterate over each character in the vehicle ID
            hash += c; // Add ASCII value of character to hash
        }
        return hash % TABLE_SIZE; // Using mod operator to ensure hash value fits within table size
    }

public:
    StolenVehicleDatabase() : hashTable(TABLE_SIZE) {} // Initialize hash table with empty lists, notice that we are not taking any initial values, but size of table is fixed

    // Add a stolen vehicle ID - O(lambda) where lambda is the load factor
    void addVehicle(const string& vehicleId) {
        int index = hashFunction(vehicleId);
        hashTable[index].push_back(vehicleId);
        // cout << "Added: " << vehicleId << " at index " << index << endl;
    }

    // Check if vehicle is stolen - O(lambda) , lambda = n/m, where n is the number of elements and m is the table size
    bool isStolen(const string& vehicleId) {
        int index = hashFunction(vehicleId);
        for (const string& id : hashTable[index]) {
            if (id == vehicleId) {
                return true;
            }
        }
        return false;
    }

    void displayChainContents() { // A rather simple display function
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
    StolenVehicleDatabase db; // Table size 20
    
    // Adding sample data of vehicle ids in the database, 40 IDs, load factor = 2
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
    // More 20
    db.addVehicle("KAS1234");
    db.addVehicle("JAM5678");
    db.addVehicle("GIL9101");
    db.addVehicle("HUN2345");
    db.addVehicle("SKR6789");
    db.addVehicle("TUR3456");
    db.addVehicle("LAY7890");
    db.addVehicle("BAG4321");
    db.addVehicle("KOH8765");
    db.addVehicle("DAD2109");
    db.addVehicle("NAR6543");
    db.addVehicle("ABB3210");
    db.addVehicle("MAN5432");
    db.addVehicle("KHU1098");
    db.addVehicle("SHA8761");
    db.addVehicle("JAC4329");
    db.addVehicle("THA6542");
    db.addVehicle("KAM3217");
    db.addVehicle("ORA5438");
    db.addVehicle("PAN1092");

    cout << "\nTesting lookups:" << endl;

    // Calculate lookup time for LHR4521
    auto start1 = chrono::high_resolution_clock::now();
    cout << "LHR4521: " << (db.isStolen("LHR4521") ? "STOLEN" : "NOT STOLEN") << endl;
    auto end1 = chrono::high_resolution_clock::now();
    auto duration1 = chrono::duration_cast<chrono::milliseconds>(end1 - start1).count();
    cout << "Lookup time for LHR4521: " << duration1 << " ms" << endl;

    // Calculate lookup time for LHR4522
    auto start2 = chrono::high_resolution_clock::now();
    cout << "LHR4522: " << (db.isStolen("LHR4522") ? "STOLEN" : "NOT STOLEN") << endl;
    auto end2 = chrono::high_resolution_clock::now();
    auto duration2 = chrono::duration_cast<chrono::milliseconds>(end2 - start2).count();
    cout << "Lookup time for LHR4522: " << duration2 << " ms" << endl;

    cout << "\nTesting lookups:" << endl;
    cout << "LHR4521: " << (db.isStolen("LHR4521") ? "STOLEN" : "NOT STOLEN") << endl;
    cout << "LHR4522: " << (db.isStolen("LHR4522") ? "STOLEN" : "NOT STOLEN") << endl;
    
    // db.displayChainContents();

    return 0;
}