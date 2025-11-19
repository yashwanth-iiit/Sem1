#include <iostream>
#include <climits>
using namespace std;

struct Node {
    int value; // The stored value
    Node** forward;  // Array of forward pointers where index represents level
    int level; // Maximum level of this node

    Node(int val, int lvl){ // Constructor : 
        value = val;
        level = lvl;
        forward = new Node*[lvl + 1]; // Array of forward pointers of size lvl+1
        for (int i = 0; i <= lvl; i++) {
            forward[i] = NULL;
        }
    }
    
    ~Node() {
        delete[] forward;
    }
};

class SkipList {
private:
    static const int MAX_LEVEL = 16; // Maximum level for this skip list
    Node* header;   // Pointer to header node (root)
    int maxLevel;   // Current maximum level in skip list
    
    int randomLevel() {
        int lvl = 0;
        while ((rand() & 1) && lvl < MAX_LEVEL) { // 50% chance to increase level, rand()&1 gives 0 or 1, if 0 break
            lvl++;
        }
        return lvl;
    }
    
public:
    SkipList() {
        maxLevel = 0;
        header = new Node(-1, MAX_LEVEL); // Create header node with value -1 and max level i.e., MAX_LEVEL
    }
    
    ~SkipList() {
        Node* curr = header->forward[0];
        while (curr != NULL) {
            Node* temp = curr;
            curr = curr->forward[0];
            delete temp;
        }
        delete header;
    }
    
    void insert(int value) { // O(log n)
        Node* update[MAX_LEVEL + 1]; // Array to hold nodes that need to be updated
        Node* curr = header;
        
        for (int i = maxLevel; i >= 0; i--) {
            while (curr->forward[i] != NULL && curr->forward[i]->value < value) {
                curr = curr->forward[i];
            }
            update[i] = curr;
        }
        
        int newLevel = randomLevel();
        if (newLevel > maxLevel) {
            for (int i = maxLevel + 1; i <= newLevel; i++) {
                update[i] = header;
            }
            maxLevel = newLevel;
        }
        
        Node* newNode = new Node(value, newLevel);
        for (int i = 0; i <= newLevel; i++) {
            newNode->forward[i] = update[i]->forward[i];
            update[i]->forward[i] = newNode;
        }
    }

    void deleteElement(int value) { // O(log n)
        Node* update[MAX_LEVEL + 1]; // Array to hold nodes that need to be updated
        Node* curr = header;
        
        for (int i = maxLevel; i >= 0; i--) {
            while (curr->forward[i] != NULL && curr->forward[i]->value < value) {
                curr = curr->forward[i];
            }
            update[i] = curr;
        }
        
        curr = curr->forward[0];
        
        while (curr != NULL && curr->value == value) {
            for (int i = 0; i <= maxLevel; i++) {
                if (update[i]->forward[i] != curr) break;
                update[i]->forward[i] = curr->forward[i];
            }
            Node* temp = curr;
            curr = curr->forward[0];
            delete temp;
        }
        
        while (maxLevel > 0 && header->forward[maxLevel] == NULL) {
            maxLevel--;
        }
    }
    
    bool search(int value) { // O(log n)
        Node* curr = header;
        for (int i = maxLevel; i >= 0; i--) {
            while (curr->forward[i] != NULL && curr->forward[i]->value < value) {
                curr = curr->forward[i];
            }
        }
        curr = curr->forward[0];
        return (curr != NULL && curr->value == value);
    }

    int countOccurrence(int value) { // O(n)
        //can be optimized to O(log n) but for simplicity using O(n)
        Node* curr = header->forward[0];
        int count = 0;
        while (curr != NULL) {
            if (curr->value == value) count++;
            else if (curr->value > value) break;
            curr = curr->forward[0];
        }
        return count;
    }

    int lowerBound(int value) { // O(log n)
        Node* curr = header;
        for (int i = maxLevel; i >= 0; i--) {
            while (curr->forward[i] != NULL && curr->forward[i]->value < value) {
                curr = curr->forward[i];
            }
        }
        curr = curr->forward[0];
        return (curr != NULL) ? curr->value : 0;
    }

    int upperBound(int value) { // O(log n)
        Node* curr = header;
        for (int i = maxLevel; i >= 0; i--) {
            while (curr->forward[i] != NULL && curr->forward[i]->value <= value) {
                curr = curr->forward[i];
            }
        }
        curr = curr->forward[0];
        return (curr != NULL) ? curr->value : 0;
    }

    int closestElement(int value) { // O(log n)
        Node* curr = header;

        // Find the largest node smaller than or equal to 'value'
        for (int i = maxLevel; i >= 0; i--) {
            while (curr->forward[i] != NULL && curr->forward[i]->value < value) {
                curr = curr->forward[i];
            }
        }

        Node* lower = curr;             // largest < value
        Node* upper = curr->forward[0]; // smallest >= value

        int diffLower = (lower && lower != header) ? abs(value - lower->value) : INT_MAX;
        int diffUpper = (upper) ? abs(value - upper->value) : INT_MAX;

        if (diffLower <= diffUpper)
            return lower->value;
        else
            return upper->value;
    }

    void print() { //O(n)
        Node* curr = header->forward[0];
        bool first = true;
        while (curr != NULL) {
            if (!first) cout << " ";
            cout << curr->value;
            first = false;
            curr = curr->forward[0];
        }
        cout << endl;
    }
};

int main() {
    SkipList sl;
    int q;
    cin >> q;
    
    while (q--) {
        int op;
        cin >> op;
        
        if (op == 1) { // insert
            int val;
            cin >> val;
            sl.insert(val);
            sl.print();
        } else if (op == 2) { // delete
            int val;
            cin >> val;
            sl.deleteElement(val);
            sl.print();
        } else if (op == 3) { // search
            int val;
            cin >> val;
            cout << (sl.search(val) ? "true" : "false") << endl;
            sl.print();
        } else if (op == 4) { // count occurrence
            int val;
            cin >> val;
            cout << sl.countOccurrence(val) << endl;
            sl.print();
        } else if (op == 5) { // lower bound
            int val;
            cin >> val;
            cout << sl.lowerBound(val) << endl;
            sl.print();
        } else if (op == 6) { // upper bound
            int val;
            cin >> val;
            cout << sl.upperBound(val) << endl;
            sl.print();
        } else if (op == 7) { // closest element
            int val;
            cin >> val;
            cout << sl.closestElement(val) << endl;
            sl.print();
        }
    }
    
    return 0;
}