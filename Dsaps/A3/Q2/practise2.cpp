#include <iostream>
#include <string>
#include <random>
#include <climits>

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

class SkipList{
    private:
        static const int MAX_LEVEL = 16;
        int currentLevel;
        SkipListNode* header;
        float probability;
        mt19937 rng;
        uniform_real_distribution<double> dist;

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
                header = new SkipListNode(INT_MIN, MAX_LEVEL);
        }

        ~SkipList() {
            SkipListNode* current = header;
            while (current) {
                SkipListNode* next = current -> forward[0];
                delete current;
                current = next;
            }
        }

        //Insert element
        void insert(int value) {
            //update contains previous elements of the node to be inserted
            SkipListNode* update[MAX_LEVEL + 1];
            SkipListNode* current = header;

            //Find position
            for (int i = currentLevel; i >= 0; i--) {
                while (current -> forward[i] != nullptr && current->forward[i]->value < value) {
                    current = current->forward[i];
                }
                update[i] = current;
            }

            //Not used anywhere?
            current = current->forward[0];

            //Generate random level
            int newLevel = randomLevel();

            if (newLevel > currentLevel) {
                for (int i = currentLevel + 1; i <= newLevel; i++) {
                    update[i] = header;
                }
                currentLevel = newLevel;
            }

            //create new node
            SkipListNode* newNode = new SkipListNode(value, newLevel);

            //update forward pointers
            for (int i = 0; i <= newLevel; i++) {
                newNode->forward[i] = update[i]->forward[i];
                update[i]->forward[i] = newNode;
            }
        }

        void deleteElement(int value) {
            SkipListNode* update[MAX_LEVEL + 1];
            SkipListNode* current = header;

            // Find nodes that come before the target value
            for (int i = currentLevel; i >= 0; i--) {
                while (current->forward[i] != nullptr && current->forward[i]->value < value)
                    current = current->forward[i];
                update[i] = current;
            }

            current = current->forward[0];

            // Delete all nodes with the given value
            while (current != nullptr && current->value == value) {
                for (int i = 0; i <= currentLevel; i++) {
                    if (update[i]->forward[i] != current) break;
                    update[i]->forward[i] = current->forward[i];
                }
                SkipListNode* toDelete = current;
                current = current->forward[0];
                delete toDelete;
            }

            // Adjust level if needed
            while (currentLevel > 0 && header->forward[currentLevel] == nullptr)
                currentLevel--;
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
        
        //Closest element to value
        int closestElement(int value) {
            if (header->forward[0] == nullptr) {
                return 0;
            }

            SkipListNode* current = header;
            SkipListNode* prev = nullptr;

            //Navigate to position
            for (int i = currentLevel; i >= 0; i--) {
                while (current->forward[i] != nullptr && current->forward[i]->value < value) {
                    current = current->forward[i];
                }
            }

            prev = current;
            current = current->forward[0];

            //If exact match
            if (current != nullptr && current->value == value) {
                return current->value;
            }

            //Check with neighbours can keep closest = 0 and minDIff = INT_MAX
            int closest = header->forward[0]->value;
            int minDiff = abs(value - closest);

            //Check with previous element(if not header)
            if (prev != header) {
                int diff = abs(value - prev->value);
                if (diff < minDiff || (diff == minDiff && prev->value < closest)) {
                    closest = prev->value;
                    minDiff = diff;
                }
            }

            //Check current element
            if (current != nullptr) {
                int diff = abs(value - current->value);
                if(diff < minDiff || (diff == minDiff && current->value < closest)) {
                    closest = current->value;
                    minDiff = diff;
                }
            }

            return closest;
        }


        //print bottollevel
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
        }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);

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
            cout << skipList.search(value) << endl;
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