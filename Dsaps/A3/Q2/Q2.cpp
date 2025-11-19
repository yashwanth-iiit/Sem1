#include <iostream>
#include <string>
#include <random>
using namespace std;

class SkipListNode {
public:
    int value;
    SkipListNode** forward;
    int level;
    
    SkipListNode(int val, int lvl) : value(val), level(lvl) {
        forward = new SkipListNode*[lvl + 1];
        for (int i = 0; i <= lvl; i++) {
            forward[i] = nullptr;
        }
    }
    
    ~SkipListNode() {
        delete[] forward;
    }
};

class SkipList {
private:
    static const int MAX_LEVEL = 16;
    int currentLevel;
    SkipListNode* header;
    float probability;
    mt19937 rng; // Mersenne Twister random number generator
    uniform_real_distribution<double> dist;
    
    // Random level generator
    int randomLevel() {
        int lvl = 0;
        while (lvl < MAX_LEVEL && dist(rng) < probability) {
            lvl++;
        }
        return lvl;
    }
    
public:
    SkipList(float prob = 0.5) : currentLevel(0), probability(prob), 
                                  rng(random_device{}()), dist() {
        // dist() uses default [0.0, 1.0) range
        header = new SkipListNode(-2147483648, MAX_LEVEL); // INT_MIN as sentinel
    }
    
    ~SkipList() {
        SkipListNode* current = header;
        while (current) {
            SkipListNode* next = current->forward[0];
            delete current;
            current = next;
        }
    }
    
    // Insert element
    void insert(int value) {
        SkipListNode* update[MAX_LEVEL + 1];
        SkipListNode* current = header;
        
        // Find position to insert
        for (int i = currentLevel; i >= 0; i--) {
            while (current->forward[i] != nullptr && current->forward[i]->value < value) {
                current = current->forward[i];
            }
            update[i] = current;
        }
        
        current = current->forward[0];
        
        // Generate random level for new node
        int newLevel = randomLevel();
        
        // Update current level if necessary
        if (newLevel > currentLevel) {
            for (int i = currentLevel + 1; i <= newLevel; i++) {
                update[i] = header;
            }
            currentLevel = newLevel;
        }
        
        // Create new node
        SkipListNode* newNode = new SkipListNode(value, newLevel);
        
        // Update forward pointers
        for (int i = 0; i <= newLevel; i++) {
            newNode->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = newNode;
        }
    }
    
    // Delete all occurrences of element
    void deleteElement(int value) {
        SkipListNode* update[MAX_LEVEL + 1];
        SkipListNode* current = header;
        
        // Find all nodes with the value
        while (true) {
            // Reset for each deletion
            for (int i = currentLevel; i >= 0; i--) {
                while (current->forward[i] != nullptr && current->forward[i]->value < value) {
                    current = current->forward[i];
                }
                update[i] = current;
            }
            
            current = current->forward[0];
            
            // If we found the value, delete it
            if (current != nullptr && current->value == value) {
                for (int i = 0; i <= currentLevel; i++) {
                    if (update[i]->forward[i] != current) break;
                    update[i]->forward[i] = current->forward[i];
                }
                
                SkipListNode* toDelete = current;
                current = header; // Reset to header for next search
                delete toDelete;
                
                // Update current level
                while (currentLevel > 0 && header->forward[currentLevel] == nullptr) {
                    currentLevel--;
                }
            } else {
                break; // No more occurrences
            }
        }
    }
    
    // Search for element
    bool search(int value) {
        SkipListNode* current = header;
        
        for (int i = currentLevel; i >= 0; i--) {
            while (current->forward[i] != nullptr && current->forward[i]->value < value) {
                current = current->forward[i];
            }
        }
        
        current = current->forward[0];
        return (current != nullptr && current->value == value);
    }
    
    // Count occurrences - O(log n + k) where k is count
    int countOccurrence(int value) {
        // First, use skip list to find first occurrence - O(log n)
        SkipListNode* current = header;
        
        for (int i = currentLevel; i >= 0; i--) {
            while (current->forward[i] != nullptr && current->forward[i]->value < value) {
                current = current->forward[i];
            }
        }
        
        // Now at bottom level, move to first occurrence
        current = current->forward[0];
        
        // Count all occurrences at bottom level - O(k)
        int count = 0;
        while (current != nullptr && current->value == value) {
            count++;
            current = current->forward[0];
        }
        
        return count;
    }
    
    // Lower bound - first element >= value
    int lowerBound(int value) {
        SkipListNode* current = header;
        
        for (int i = currentLevel; i >= 0; i--) {
            while (current->forward[i] != nullptr && current->forward[i]->value < value) {
                current = current->forward[i];
            }
        }
        
        current = current->forward[0];
        
        if (current != nullptr) {
            return current->value;
        }
        return 0;
    }
    
    // Upper bound - first element > value
    int upperBound(int value) {
        SkipListNode* current = header;
        
        for (int i = currentLevel; i >= 0; i--) {
            while (current->forward[i] != nullptr && current->forward[i]->value <= value) {
                current = current->forward[i];
            }
        }
        
        current = current->forward[0];
        
        if (current != nullptr) {
            return current->value;
        }
        return 0;
    }
    
    // Closest element to value
    int closestElement(int value) {
        if (header->forward[0] == nullptr) {
            return 0; // Empty list
        }
        
        SkipListNode* current = header;
        SkipListNode* prev = nullptr;
        
        // Navigate to position
        for (int i = currentLevel; i >= 0; i--) {
            while (current->forward[i] != nullptr && current->forward[i]->value < value) {
                current = current->forward[i];
            }
        }
        
        prev = current;
        current = current->forward[0];
        
        // If exact match
        if (current != nullptr && current->value == value) {
            return current->value;
        }
        
        // Compare with neighbors
        int closest = header->forward[0]->value; // Start with first element
        int minDiff = abs(value - closest);
        
        // Check previous element (if not header)
        if (prev != header) {
            int diff = abs(value - prev->value);
            if (diff < minDiff || (diff == minDiff && prev->value < closest)) {
                closest = prev->value;
                minDiff = diff;
            }
        }
        
        // Check current element
        if (current != nullptr) {
            int diff = abs(value - current->value);
            if (diff < minDiff || (diff == minDiff && current->value < closest)) {
                closest = current->value;
                minDiff = diff;
            }
        }
        
        return closest;
    }
    
    // Print bottom level (for debugging)
    void printBottomLevel() {
        SkipListNode* current = header->forward[0];
        
        if (current == nullptr) {
            cout << "empty" << endl;
            return;
        }
        
        bool first = true;
        while (current != nullptr) {
            if (!first) cout << " ";
            cout << current->value;
            first = false;
            current = current->forward[0];
        }
        cout << endl;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    SkipList skipList;
    int q;
    cin >> q;
    
    while (q--) {
        int operation;
        cin >> operation;
        
        if (operation == 1) {
            int value;
            cin >> value;
            skipList.insert(value);
            skipList.printBottomLevel();
        } 
        else if (operation == 2) {
            int value;
            cin >> value;
            skipList.deleteElement(value);
            skipList.printBottomLevel();
        } 
        else if (operation == 3) {
            int value;
            cin >> value;
            bool found = skipList.search(value);
            cout << (found ? "true" : "false") << endl;
            skipList.printBottomLevel();
        } 
        else if (operation == 4) {
            int value;
            cin >> value;
            int count = skipList.countOccurrence(value);
            cout << count << endl;
            skipList.printBottomLevel();
        } 
        else if (operation == 5) {
            int value;
            cin >> value;
            int result = skipList.lowerBound(value);
            cout << result << endl;
            skipList.printBottomLevel();
        } 
        else if (operation == 6) {
            int value;
            cin >> value;
            int result = skipList.upperBound(value);
            cout << result << endl;
            skipList.printBottomLevel();
        } 
        else if (operation == 7) {
            int value;
            cin >> value;
            int result = skipList.closestElement(value);
            cout << result << endl;
            skipList.printBottomLevel();
        }
    }
    
    return 0;
}