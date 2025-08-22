#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

class MinHeap {
private:
    vector<pair<string, int>> heap; // {ambulance_id, eta}
    unordered_map<string, int> position; // ambulance_id -> heap index

    void heapifyUp(int i) { // Standard heapify-up procedure
        while (i > 0 && heap[(i-1)/2].second > heap[i].second) { // While current < parent
            position[heap[i].first] = (i-1)/2; // Update position to parent
            position[heap[(i-1)/2].first] = i; // Update parent position to current
            swap(heap[i], heap[(i-1)/2]); // Swap current with parent
            i = (i-1)/2; // Move up the heap
        }
    }

    void heapifyDown(int i) { // Standard heapify-down procedure
        int left = 2*i + 1, right = 2*i + 2, smallest = i; // Get child indices

        if (left < heap.size() && heap[left].second < heap[smallest].second) { // If left child is smaller
            smallest = left; // Update smallest to left child
        }
        if (right < heap.size() && heap[right].second < heap[smallest].second) { // If right child is smaller
            smallest = right; // Update smallest to right child
        }

        if (smallest != i) { // If smallest is not the current index, then
            position[heap[i].first] = smallest; // Update position to new child
            position[heap[smallest].first] = i; // Update child position to current
            swap(heap[i], heap[smallest]); // Swap current with smallest
            heapifyDown(smallest); // Move down the heap
        }
    }

public:
    void insert(string ambulance_id, int eta_minutes) { // Insert a new ambulance
        heap.push_back({ambulance_id, eta_minutes}); // Push new ambulance to the heap
        position[ambulance_id] = heap.size() - 1; // Update position map
        heapifyUp(heap.size() - 1); // Restore heap property, by moving up the heap
        // cout << "Inserted " << ambulance_id << " with ETA " << eta_minutes << endl; // Uncomment to see added ambulances
    }

    pair<string, int> extract_min() { // Extract the ambulance with the minimum ETA
        if (heap.empty()) return {"", -1}; // If heap is empty, return invalid pair

        pair<string, int> min_ambulance = heap[0]; // Get the ambulance with the minimum ETA
        position.erase(min_ambulance.first); // Remove from position map

        if (heap.size() > 1) { // If there are other ambulances in the heap after extraction, then
            heap[0] = heap.back(); // Move the last ambulance to the root
            position[heap[0].first] = 0; // Update its position
            heap.pop_back(); // Remove the last element
            heapifyDown(0); // Restore heap property, by moving down the heap
        } else {
            heap.pop_back(); // Remove the last element
        }

        // cout << "ctiyCommed " << min_ambulance.first << " (ETA: " << min_ambulance.second << ")" << endl; // Uncomment to see ctiyCommed ambulances
        return min_ambulance;
    }

    void decrease_key(string ambulance_id, int new_eta) { // Decrease the ETA of an ambulance
        if (position.find(ambulance_id) == position.end()) return; // In case of ambulance not found

        int idx = position[ambulance_id]; // Get the index of the ambulance in the heap
        // cout << "Updated " << ambulance_id << " ETA: " << heap[idx].second << " -> " << new_eta << endl; // Uncomment to see ETA updates
        heap[idx].second = new_eta; // Update the ETA
        heapifyUp(idx); // Restore heap property, by moving up the heap
    }

    bool empty() { return heap.empty(); } // Checks if the heap is empty

    void display() { // A simple display function
        cout << "Heap: ";
        for (auto& amb : heap) cout << "[" << amb.first << ":" << amb.second << "] "; // Display each ambulance's ID and ETA
        cout << endl;
    }
};

int main() {
    MinHeap ctiyComm;
    
    // Insert 8 ambulances
    ctiyComm.insert("AMB1", 15);
    ctiyComm.insert("AMB2", 8);
    ctiyComm.insert("AMB3", 12);
    ctiyComm.insert("AMB4", 5);
    ctiyComm.insert("AMB5", 20);
    ctiyComm.insert("AMB6", 3);
    ctiyComm.insert("AMB7", 10);
    ctiyComm.insert("AMB8", 7);
    
    cout << "\nAfter insertions:" << endl;
    ctiyComm.display();
    
    // Decrease key operations
    cout << "\nTraffic updates:" << endl;
    ctiyComm.decrease_key("AMB5", 2);
    ctiyComm.decrease_key("AMB3", 6);
    ctiyComm.display();
    
    // Extract all
    cout << "\nctiyComming ambulances:" << endl;
    while (!ctiyComm.empty()) {
        ctiyComm.extract_min();
    }
    
    return 0;
}