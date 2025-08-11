#include "bits/stdc++.h"
using namespace std;


#define endl '\n'
#define FOR(i, a, b) for (int i = (a); i < (b); ++i)
#define FORD(i, a, b) for (int i = (a); i >= (b); --i)
#define ALL(x) (x).begin(), (x).end()
#define SZ(x) ((int)(x).size())
#define PB push_back
#define MP make_pair
#define F first
#define S second
#define INF 1e18
#define MOD 1000000007

typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;

unordered_map<long, long> memo;

int fastfib(long n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    if (n == 2) return 1;

    if (memo.find(n) != memo.end()) return memo[n];


    long x = fastfib(n / 2 - 1);
    long y = fastfib(n / 2);
    long z = x+y;
    if(n%2 == 0){
        memo[n] = ((z*y)%MOD + (y*x)%MOD + MOD)%MOD;
    }
    else{
        memo[n] = ((z*z)%MOD + (y*y)%MOD + MOD)%MOD;
    }
    return memo[n];
}

int main(){
    ios::sync_with_stdio(false); 
    cin.tie(nullptr);
    cout.tie(nullptr);
    
    long n; cin >> n;
    cout << fastfib(n) << endl;
    

    return 0;
}