#include <iostream>
#include <string>
#include <vector>
using namespace std;

using ull = unsigned long long;
using ll = long long;

class BloomFilter {
    vector<unsigned char> bits;
    ll size;
    int k;

    ull hash1(const string &s) {
        ull h = 5381;
        for (char c : s) h = ((h << 5) + h) + c;
        return h;
    }

    ull hash2(const string &s) {
        ull h = 1469598103934665603ULL;
        for (char c : s) {
            h ^= (ull)c;
            h *= 1099511628211ULL;
        }
        return h;
    }

public:
    BloomFilter(ll sz = 8LL * 1024 * 1024 * 8, int k_ = 3) {
        size = sz;
        // assign is used instead of resize for optimization to reset all bits
        bits.assign(size / 8, 0);
        k = k_;
    }

    void clear() {
        bits.assign(size / 8, 0);
    }

    void add(const string &s) {
        ull h1 = hash1(s);
        ull h2 = hash2(s);
        for (int i = 0; i < k; i++) {
            ull pos = (h1 + i * h2) % size;
            // |= used to set the bit at pos to 1  
            bits[pos / 8] |= (1 << (pos % 8));
        }
    }

    bool possiblyExists(const string &s) {
        ull h1 = hash1(s);
        ull h2 = hash2(s);
        for (int i = 0; i < k; i++) {
            ull pos = (h1 + i * h2) % size;
            if (!(bits[pos / 8] & (1 << (pos % 8)))) return false;
        }
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    BloomFilter bf;

    while (t--) {
        int n;
        cin >> n;
        bf.clear();
        for (int i = 0; i < n; i++) {
            string s;
            cin >> s;
            bool seen = bf.possiblyExists(s);
            cout << (seen ? "1\n" : "0\n");
            if (!seen) bf.add(s);
        }
    }
    return 0;
}
