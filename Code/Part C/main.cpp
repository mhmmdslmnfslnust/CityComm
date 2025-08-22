#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct AVLNode {
    string facility_id;
    int usage_count;
    int height;
    int subtree_size; // For median calculation
    AVLNode* left;
    AVLNode* right;
    
    AVLNode(string id, int usage) : facility_id(id), usage_count(usage), 
                                    height(1), subtree_size(1), left(nullptr), right(nullptr) {}
};

class AVLTree {
private:
    AVLNode* root;
    
    int getHeight(AVLNode* node) {
        return node ? node->height : 0; // If node exists then returns height attribute else hieght of tree is 0
    }
    
    int getSize(AVLNode* node) {
        return node ? node->subtree_size : 0; // If node exists then returns subtree_size attribute else size of tree is 0
    }
    
    void updateNode(AVLNode* node) {
        if (node) {
            node->height = 1 + max(getHeight(node->left), getHeight(node->right)); // Updates the height of the node
            node->subtree_size = 1 + getSize(node->left) + getSize(node->right); // Updates the subtree size of the node
        }
    }
    
    int getBalance(AVLNode* node) {
        return node ? getHeight(node->left) - getHeight(node->right) : 0; // Returns the balance factor of the node, and returns 0 if node is null
    }

    AVLNode* rotateRight(AVLNode* y) { // Right rotation
        AVLNode* x = y->left;
        y->left = x->right;
        x->right = y;
        updateNode(y);
        updateNode(x);
        return x;
    }

    AVLNode* rotateLeft(AVLNode* x) { // Left rotation
        AVLNode* y = x->right;
        x->right = y->left;
        y->left = x;
        updateNode(x);
        updateNode(y);
        return y;
    }
    
    AVLNode* insert(AVLNode* node, string facility_id, int usage_count) {
        // Standard BST insertion
        if (!node) return new AVLNode(facility_id, usage_count);
        
        if (usage_count < node->usage_count) { // A recursive function to insert with logic of standard Binary Search Tree, this will be rotated to balance it
            node->left = insert(node->left, facility_id, usage_count);
        } else if (usage_count > node->usage_count) {
            node->right = insert(node->right, facility_id, usage_count);
        } else {
            return node; // No duplicates
        }

        updateNode(node); // Updates the height and size of the node
        int balance = getBalance(node); // To see how tree is imbalanced to apply corresponding rotation

        if (balance > 1 && usage_count < node->left->usage_count)        // Left Left Case
            return rotateRight(node);
        
        if (balance < -1 && usage_count > node->right->usage_count)        // Right Right Case
            return rotateLeft(node);
        
        if (balance > 1 && usage_count > node->left->usage_count) {        // Left Right Case
            node->left = rotateLeft(node->left);
            return rotateRight(node);
        }
        
        if (balance < -1 && usage_count < node->right->usage_count) {        // Right Left Case
            node->right = rotateRight(node->right);
            return rotateLeft(node);
        }
        
        return node;
    }
    
    int rangeCount(AVLNode* node, int min, int max) {
        if (!node) return 0; // If node is null, return 0
        
        int count = 0; // A counter variable to save result
        
        // If current node is in range, recurse to get result
        if (node->usage_count >= min && node->usage_count <= max) {
            count = 1;
        }
        
        // Recursively count in left and right subtrees
        if (node->usage_count > min) { // If current node's usage is greater than min, check left subtree
            count += rangeCount(node->left, min, max);
        }
        if (node->usage_count < max) { // If current node's usage is less than max, check right subtree
            count += rangeCount(node->right, min, max);
        }

        return count;
    }

    AVLNode* findKthSmallest(AVLNode* node, int k) { // Find the k-th smallest node
        if (!node) return nullptr; // If node is null, return nullptr

        int leftSize = getSize(node->left); // Get the size of the left subtree by use of previous function

        if (k == leftSize + 1) { // If k is equal to the size of the left subtree + 1, current node is the k-th smallest
            return node;
        } else if (k <= leftSize) { // If k is less than or equal to the size of the left subtree, recurse left
            return findKthSmallest(node->left, k); // until first condition is met
        } else {
            return findKthSmallest(node->right, k - leftSize - 1); // Recurse right with updated k, this is case when k is greater than leftSize + 1
        }
    }
    
    void inorderTraversal(AVLNode* node, vector<pair<string, int>>& result) { // Standard inorder traversal, LVR
        if (!node) return; // If node is null, return
        inorderTraversal(node->left, result); // Recurse on left child, L
        result.push_back({node->facility_id, node->usage_count}); // Add current node's data, V
        inorderTraversal(node->right, result); // Recurse on right child, R
    }

public:
    AVLTree() : root(nullptr) {} // Default constructor

    void insert(string facility_id, int usage_count) { // Public insert function
        root = insert(root, facility_id, usage_count);
        cout << "Inserted " << facility_id << " with usage " << usage_count << endl;
    }

    int range_query(int min, int max) { // Public range query function
        int count = rangeCount(root, min, max);
        cout << "Facilities with usage between " << min << "-" << max << ": " << count << endl;
        return count;
    }
    
    int median_usage() { // This function is to find median usage
        if (!root) return -1; // If tree is empty, return -1

        int totalNodes = getSize(root); // Total number of nodes

        if (totalNodes % 2 == 1) { // If Odd number of nodes
            AVLNode* median = findKthSmallest(root, (totalNodes + 1) / 2); // Find the middle node, in this case
            cout << "Median usage (odd): " << median->usage_count << endl; // A message, can skip this
            return median->usage_count; // Return the value
        } else {             // In case of Even number of node returning average of middle two
            AVLNode* median1 = findKthSmallest(root, totalNodes / 2); // First middle
            AVLNode* median2 = findKthSmallest(root, totalNodes / 2 + 1); // Second middle
            int medianValue = (median1->usage_count + median2->usage_count) / 2; // Average of two middle values as median
            cout << "Median usage (even): " << medianValue << endl; // A message for app user, can skip this
            return medianValue;
        }
    }

    void display() { // A simple display function
        vector<pair<string, int>> facilities; // Vector to hold facilities data
        inorderTraversal(root, facilities); // Perform inorder traversal to fill the vector
        cout << "Facilities (sorted by usage): "; // A message for user
        for (auto& f : facilities) { // Iterate over facilities
            cout << "[" << f.first << ":" << f.second << "] "; // Print first (facility ID) and second (usage count)
        }
        cout << endl;
    }
    
    int getTreeSize() {
        return getSize(root);
    }
};

int main() {
    cout << "=== CityComm Public Facility Usage Statistics ===" << endl;
    cout << "AVL Tree Implementation" << endl;
    cout << "=================================================" << endl;
    
    AVLTree facilityTree;
    
    cout << "\nInserting 12 facilities with usage data:" << endl;
    
    // Insert 12 facilities with varying usage counts
    facilityTree.insert("PARK_A", 150);
    facilityTree.insert("LIBRARY_1", 89);
    facilityTree.insert("POOL_C", 220);
    facilityTree.insert("GYM_B", 45);
    facilityTree.insert("MUSEUM", 178);
    facilityTree.insert("THEATER", 95);
    facilityTree.insert("STADIUM", 300);
    facilityTree.insert("PLAZA", 67);
    facilityTree.insert("CENTER", 134);
    facilityTree.insert("HALL_A", 201);
    facilityTree.insert("COURT_B", 112);
    facilityTree.insert("GARDEN", 156);
    
    cout << "\nTree contents:" << endl;
    facilityTree.display();
    cout << "Total facilities: " << facilityTree.getTreeSize() << endl;
    
    cout << "\n=== Range Queries ===" << endl;
    facilityTree.range_query(50, 150);   // Low to medium usage
    facilityTree.range_query(100, 200);  // Medium to high usage
    facilityTree.range_query(200, 350);  // High usage only
    
    cout << "\n=== Median Usage Analysis ===" << endl;
    facilityTree.median_usage();
    
    // Add one more to test even number scenario
    cout << "\nAdding one more facility:" << endl;
    facilityTree.insert("CLINIC", 88);
    facilityTree.median_usage();
    
    cout << "\nFinal tree state:" << endl;
    facilityTree.display();
    
    return 0;
}
