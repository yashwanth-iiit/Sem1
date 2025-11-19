#include <iostream>
#include <string>
#include <vector>
using namespace std;

using ull = unsigned long long;

// --- Hash for strings ---
ull hashString(const string &s) {
    ull h = 5381;
    for (char c : s) h = ((h << 5) + h) + c;
    return h;
}

// --- Hash for integer keys ---
ull hashLong(long long k) {
    k ^= k >> 33;
    k *= 1099511628211ULL;
    k ^= k >> 33;
    return k;
}

struct StringPoolEntry {
    int pool_id = -1;
    bool used = false;
};  

class StringPool {
    vector<StringPoolEntry> table;
    int capacity;
public:
    StringPool(int cap = 100003) {
        capacity = cap;
        table.resize(capacity);
    }

    int findOrAdd(const string &val, vector<string> &stringStorage) {
        ull idx = hashString(val) % capacity;
        for (int i = 0; i < capacity; i++) {
            ull j = (idx + i) % capacity;
            if (!table[j].used) {
                stringStorage.push_back(val);
                int new_id = (int)stringStorage.size() - 1;
                table[j].used = true;
                table[j].pool_id = new_id;
                return new_id;
            }
            if (stringStorage[table[j].pool_id] == val) {
                return table[j].pool_id;
            }
        }
        return -1;
    }
};

struct IntKeyEntry {
    long long key;
    int pool_id = -1;
    bool used = false;
};

class IntKeyMap {
    vector<IntKeyEntry> table;
    int capacity;
public:
    IntKeyMap(int cap = 100003) {
        capacity = cap;
        table.resize(capacity);
    }

    void put(long long key, int pool_id) {
        ull idx = hashLong(key) % capacity;
        for (int i = 0; i < capacity; i++) {
            ull j = (idx + i) % capacity;
            if (!table[j].used || table[j].key == key) {
                table[j].key = key;
                table[j].pool_id = pool_id;
                table[j].used = true;
                return;
            }
        }
    }

    int get(long long key) {
        ull idx = hashLong(key) % capacity;
        for (int i = 0; i < capacity; i++) {
            ull j = (idx + i) % capacity;
            if (!table[j].used) return -1;
            if (table[j].key == key) return table[j].pool_id;
        }
        return -1;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        int capacity = n * 2 + 7;
        vector<string> stringStorage;
        stringStorage.reserve(n);

        StringPool stringPool(capacity);
        IntKeyMap intKeyMap(capacity);

        for (int i = 0; i < n; i++) {
            int type;
            cin >> type;
            if (type == 0) {
                long long id;
                string s;
                cin >> id >> s;
                int pool_id = stringPool.findOrAdd(s, stringStorage);
                intKeyMap.put(id, pool_id);
            } else if(type == 1) {
                long long id;
                cin >> id;
                int pool_id = intKeyMap.get(id);
                if (pool_id == -1) cout << "0\n";
                else cout << stringStorage[pool_id] << "\n";
            }
            else{
                cout << "Invalid Query Type\n";
            }
        }
    }
    return 0;
}
