#include <iostream>
#include <vector>
#include <unordered_map>
using namespace std;

class MinHeap {
private:
    vector<pair<string, int>> heap; // {ambulance_id, eta}
    unordered_map<string, int> position; // ambulance_id -> heap index
    
    void heapifyUp(int i) {
        while (i > 0 && heap[(i-1)/2].second > heap[i].second) {
            position[heap[i].first] = (i-1)/2;
            position[heap[(i-1)/2].first] = i;
            swap(heap[i], heap[(i-1)/2]);
            i = (i-1)/2;
        }
    }
    
    void heapifyDown(int i) {
        int left = 2*i + 1, right = 2*i + 2, smallest = i;
        
        if (left < heap.size() && heap[left].second < heap[smallest].second)
            smallest = left;
        if (right < heap.size() && heap[right].second < heap[smallest].second)
            smallest = right;
            
        if (smallest != i) {
            position[heap[i].first] = smallest;
            position[heap[smallest].first] = i;
            swap(heap[i], heap[smallest]);
            heapifyDown(smallest);
        }
    }

public:
    void insert(string ambulance_id, int eta_minutes) {
        heap.push_back({ambulance_id, eta_minutes});
        position[ambulance_id] = heap.size() - 1;
        heapifyUp(heap.size() - 1);
        cout << "Inserted " << ambulance_id << " with ETA " << eta_minutes << endl;
    }
    
    pair<string, int> extract_min() {
        if (heap.empty()) return {"", -1};
        
        pair<string, int> min_ambulance = heap[0];
        position.erase(min_ambulance.first);
        
        if (heap.size() > 1) {
            heap[0] = heap.back();
            position[heap[0].first] = 0;
            heap.pop_back();
            heapifyDown(0);
        } else {
            heap.pop_back();
        }
        
        cout << "Dispatched " << min_ambulance.first << " (ETA: " << min_ambulance.second << ")" << endl;
        return min_ambulance;
    }
    
    void decrease_key(string ambulance_id, int new_eta) {
        if (position.find(ambulance_id) == position.end()) return;
        
        int idx = position[ambulance_id];
        cout << "Updated " << ambulance_id << " ETA: " << heap[idx].second << " -> " << new_eta << endl;
        heap[idx].second = new_eta;
        heapifyUp(idx);
    }
    
    bool empty() { return heap.empty(); }
    
    void display() {
        cout << "Heap: ";
        for (auto& amb : heap) cout << "[" << amb.first << ":" << amb.second << "] ";
        cout << endl;
    }
};

int main() {
    MinHeap dispatch;
    
    // Insert 8 ambulances
    dispatch.insert("AMB1", 15);
    dispatch.insert("AMB2", 8);
    dispatch.insert("AMB3", 12);
    dispatch.insert("AMB4", 5);
    dispatch.insert("AMB5", 20);
    dispatch.insert("AMB6", 3);
    dispatch.insert("AMB7", 10);
    dispatch.insert("AMB8", 7);
    
    cout << "\nAfter insertions:" << endl;
    dispatch.display();
    
    // Decrease key operations
    cout << "\nTraffic updates:" << endl;
    dispatch.decrease_key("AMB5", 2);
    dispatch.decrease_key("AMB3", 6);
    dispatch.display();
    
    // Extract all
    cout << "\nDispatching ambulances:" << endl;
    while (!dispatch.empty()) {
        dispatch.extract_min();
    }
    
    return 0;
}