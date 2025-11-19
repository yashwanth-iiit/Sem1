#include <iostream>
#include <string>
#include <vector>

using namespace std;

//Rolling hash computation
class StringHash {
    private:
        static const long long MOD1 = 1e9 + 7;
        static const long long MOD2 = 1e9 + 9;
        static const long long BASE1 = 31;
        static const long long BASE2 = 37;

    public:
        static pair<long long, long long> computeHash(const string& s) {
            long long h1 = 0, h2 = 0;
            long long p1 = 1, p2 = 1;

            for (char c : s) {
                h1 = (h1 + (c - 'a' + 1) * p1) % MOD1;
                h2 = (h2 + (c - 'a' + 1) * p2) % MOD2;
                p1 = (p1 * BASE1) % MOD1;
                p2 = (p2 * BASE2) % MOD2;
            }

            return {h1, h2};
        }
};

//Bloom Filter
class BloomFilter {
    private :
        static const int SIZE = 1 << 23;
        vector<bool> bits;

        int hash1(long long h1, long long h2){
            return((h1 ^ h2) % SIZE + SIZE) % SIZE;
        }

        int hash2(long long h1, long long h2){
            return ((h1 * 7919 + h2) % SIZE + SIZE) % SIZE;
        }

        int hash3(long long h1, long long h2){
            return ((h1 + h2 * 7919) % SIZE + SIZE) % SIZE;
        }

        int hash4(long long h1, long long h2){
            return ((h1 * 31 + h2 * 37) % SIZE + SIZE) % SIZE;
        }

    public :
        BloomFilter() : bits(SIZE, false) {}

        void clear() {
            fill(bits.begin(), bits.end(), false);
        }

        void insert(long long h1, long long h2) {
            bits[hash1(h1,h2)] = true;
            bits[hash2(h1,h2)] = true;
            bits[hash3(h1,h2)] = true;
            bits[hash4(h1,h2)] = true;
        }

        bool possiblyContains(long long h1, long long h2) {
            return  bits[hash1(h1,h2)] &&
                    bits[hash2(h1,h2)] &&
                    bits[hash3(h1,h2)] &&
                    bits[hash4(h1,h2)];
        }
};

class HashTable {
private:
    static const int CAPACITY = 1 << 18;

    struct Entry{
        long long h1, h2;
        bool occupied;
        Entry() : h1(0), h2(0), occupied(false) {}
    };

    vector<Entry> table;

    int getindex(long long h1, long long h2, int attempt) {
        return ((h1 + attempt * h2 + attempt * attempt) % CAPACITY + CAPACITY) % CAPACITY;
    }

public:
    HashTable() : table(CAPACITY) {}

    bool insert(long long h1, long long h2) {
        for (int i = 0; i < CAPACITY; i++) {
            int idx = getindex(h1,h2,i);

            if(!table[idx].occupied) {
                table[idx].h1 = h1;
                table[idx].h2 = h2;
                table[idx].occupied = true;
                return false; // Not seen Before
            }

            if (table[idx].h1 == h1 && table[idx].h2 == h2) {
                return true;//Already exists
            }
        }
        return false;//Program should not even come here - SIZING issue
    }

    void clear() {
        for (auto& entry: table) {
            entry.occupied = false;
        }
    }
};

int main() {
    ios_base :: sync_with_stdio(false);
    cin.tie(0);

    int t; cin >> t;

    BloomFilter bf;
    HashTable hashtable;

    while(t--) {
        int n;
        cin >> n;

        bf.clear();
        hashtable.clear();

        for (int i = 0; i < n; i++) {
            string s;
            cin >> s;

            auto [h1,h2] = StringHash::computeHash(s);

            //First check BF for quick rejection
            if(!bf.possiblyContains(h1,h2)) {
                cout << "0\n";
                bf.insert(h1,h2);
                hashtable.insert(h1,h2);
            } else {
                bool exists = hashtable.insert(h1, h2);
                cout << (exists ? "1" : "0") << "\n";
                if (!exists) {
                    bf.insert(h1,h2);
                }
            }
        }
    }

    return 0;
}