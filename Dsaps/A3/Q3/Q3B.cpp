#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Optimized String Pool with reverse lookup
class StringPool {
private:
    static const int CAPACITY = 524288; // 2^19
    static const int MAX_UNIQUE = 100000; // Expected max unique strings
    
    struct PoolEntry {
        string str;
        int id;
        PoolEntry() : id(-1) {}
    };
    
    vector<PoolEntry> pool;
    vector<int> idToIndex;   // Direct lookup: ID → pool index
    int nextId;
    
    // Dual hash for better distribution
    unsigned int hash1(const string& s) {
        unsigned int h = 0;
        for (char c : s) {
            h = h * 31 + (c - 'a' + 1);
        }
        return h % CAPACITY;
    }
    
    unsigned int hash2(const string& s) {
        unsigned int h = 0;
        for (char c : s) {
            h = h * 37 + (c - 'a' + 1);
        }
        return (h % (CAPACITY - 1)) + 1;
    }
    
    int findSlot(const string& s, unsigned int h1, unsigned int h2) {
        for (int i = 0; i < CAPACITY; i++) {
            int idx = (h1 + i * h2) % CAPACITY;
            if (pool[idx].id == -1) return idx;
            if (pool[idx].str == s) return idx;
        }
        return -1;
    }
    
public:
    StringPool() : pool(CAPACITY), nextId(0) {
        idToIndex.reserve(MAX_UNIQUE);
    }
    
    int intern(const string& s) {
        unsigned int h1 = hash1(s);
        unsigned int h2 = hash2(s);
        int idx = findSlot(s, h1, h2);
        
        if (idx == -1) return -1; // Should not happen
        
        // String already exists
        if (pool[idx].id != -1) {
            return pool[idx].id;
        }
        
        // New string - store it
        pool[idx].str = s;
        pool[idx].id = nextId;
        idToIndex.push_back(idx);
        
        return nextId++;
    }
    
    const string& getString(int id) {
        static const string empty = "";
        if (id < 0 || id >= (int)idToIndex.size()) return empty;
        return pool[idToIndex[id]].str;
    }
    
    void clear() {
        // Only clear used slots for efficiency
        for (int id = 0; id < nextId; id++) {
            if (id < (int)idToIndex.size()) {
                int idx = idToIndex[id];
                pool[idx].str.clear();
                pool[idx].id = -1;
            }
        }
        idToIndex.clear();
        nextId = 0;
    }
};

// Optimized Associative Array with double hashing
class AssociativeArray {
private:
    static const int CAPACITY = 524288; // 2^19
    
    struct Entry {
        long long key;
        int poolId;
        bool occupied;
        Entry() : key(0), poolId(-1), occupied(false) {}
    };
    
    vector<Entry> table;
    
    // Double hashing for better distribution
    unsigned int hash1(unsigned long long key) {
        return key % CAPACITY;
    }
    
    unsigned int hash2(unsigned long long key) {
        return (key % (CAPACITY - 1)) + 1;
    }
    
public:
    AssociativeArray() : table(CAPACITY) {}
    
    void put(long long key, int poolId) {
        unsigned long long k = key;
        unsigned int h1 = hash1(k);
        unsigned int h2 = hash2(k);
        
        for (int i = 0; i < CAPACITY; i++) {
            int idx = (h1 + i * h2) % CAPACITY;
            
            if (!table[idx].occupied) {
                table[idx].key = key;
                table[idx].poolId = poolId;
                table[idx].occupied = true;
                return;
            }
            
            if (table[idx].key == key) {
                table[idx].poolId = poolId;
                return;
            }
        }
    }
    
    int get(long long key) {
        unsigned long long k = key;
        unsigned int h1 = hash1(k);
        unsigned int h2 = hash2(k);
        
        for (int i = 0; i < CAPACITY; i++) {
            int idx = (h1 + i * h2) % CAPACITY;
            
            if (!table[idx].occupied) {
                return -1;
            }
            
            if (table[idx].key == key) {
                return table[idx].poolId;
            }
        }
        
        return -1;
    }
    
    void clear() {
        for (auto& entry : table) {
            entry.occupied = false;
        }
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t;
    cin >> t;
    
    StringPool pool;
    AssociativeArray assoc;
    
    while (t--) {
        int n;
        cin >> n;
        
        pool.clear();
        assoc.clear();
        
        for (int i = 0; i < n; i++) {
            int type;
            cin >> type;
            
            if (type == 0) {
                long long key;
                string value;
                cin >> key >> value;
                
                int poolId = pool.intern(value);
                assoc.put(key, poolId);
                
            } else {
                long long key;
                cin >> key;
                
                int poolId = assoc.get(key);
                
                if (poolId == -1) {
                    cout << "0\n";
                } else {
                    cout << pool.getString(poolId) << "\n";
                }
            }
        }
    }
    
    return 0;
}