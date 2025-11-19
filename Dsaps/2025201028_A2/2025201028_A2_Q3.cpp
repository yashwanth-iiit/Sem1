#include <iostream>
#include <cstring>
#include <climits>

using namespace std;

int MAXN = 100;
long long INF = LLONG_MAX;
long long dp3[50][50][50][2];
int a, b, c;

long long optimalBST(long long* freq, int n){

    long long dp[MAXN][MAXN];
    int root[MAXN][MAXN];
    long long prefix[MAXN];

    memset(dp,0,sizeof(dp));
    memset(root, 0, sizeof(root));
    memset(prefix, 0, sizeof(prefix));

    for(int i = 0; i < n; i++){
        prefix[i+1] = prefix[i] + freq[i];
        dp[i][i] = freq[i];
        root[i][i] = i;
    }
    
    for(int len = 2; len <= n; len++){
        for(int i = 0; i <= n-len; i++){
            int j = i + len - 1;
            dp[i][j] = INF;

            int l = root[i][j-1];
            int r = root[i+1][j];
            for(int k = l; k <= r; k++){
                
                long long lTree = (k > i) ? dp[i][k-1] : 0;
                long long rTree = (k < j) ? dp[k+1][j] : 0;

                long long cost = lTree + rTree + (prefix[j+1] - prefix[i]);

                if(cost < dp[i][j]){
                    dp[i][j] = cost;
                    root[i][j] = k;
                }
            }
        }
    }
    
    return dp[0][n-1];
}

// long long optimalBST2(long long* freq, int n){

//     long long dpL[MAXN][MAXN];
//     long long dpR[MAXN][MAXN];
//     int root[MAXN][MAXN];
//     long long prefix[MAXN];

//     memset(dpL,0,sizeof(dpL));
//     memset(dpR,0,sizeof(dpR));
//     memset(root, 0, sizeof(root));
//     memset(prefix, 0, sizeof(prefix));

//     for(int i = 0; i < n; i++){
//         prefix[i+1] = prefix[i] + freq[i];
//     }
    
//     for(int len = 1; len <= n; len++){
//         for(int i = 0; i <= n-len; i++){
//             int j = i+len-1;

//             long long minL = INF;
//             long long minR = INF;

//             long long sum_ij = prefix[j+1] - prefix[i];

//             for(int k = i; k <= j; k++){
//                 long long sum_left = (k>i) ? (prefix[k] - prefix[i]): 0;
//                 long long sum_right = (k<j) ? (prefix[j+1] - prefix[k+1]) : 0;

//                 long long pos = k+1;

//                 long long costL = pos * sum_left + ((k > i) ? dpR[i][k - 1] : 0);
//                 long long costR = -pos * sum_right + ((k < j) ? dpL[k + 1][j] : 0);

//                 long cost = costL + costR;

//                 long long valL = pos * sum_ij + cost;
//                 if(valL < minL)
//                     minL = valL;
                
//                 long long valR = -pos * sum_ij + cost;
//                 if(valR < minR)
//                     minR = valR;
//             }
//             dpL[i][j] = minL;
//             dpR[i][j] = minR;
//         }   
//     }

//     return dpL[0][n-1];

// }

long long optimalBST2(long long* freq, int n){

    long long dpL[MAXN][MAXN];
    long long dpR[MAXN][MAXN];
    int root[MAXN][MAXN];
    long long prefix[MAXN];

    memset(dpL,0,sizeof(dpL));
    memset(dpR,0,sizeof(dpR));
    memset(root, 0, sizeof(root));
    memset(prefix, 0, sizeof(prefix));

    // Build prefix sum array
    cout << "\n=== Building Prefix Sum Array ===" << endl;
    for(int i = 0; i < n; i++){
        prefix[i+1] = prefix[i] + freq[i];
        cout << "prefix[" << i+1 << "] = " << prefix[i+1] << " (freq[" << i << "] = " << freq[i] << ")" << endl;
    }
    
    cout << "\n=== Starting DP Computation ===" << endl;
    // Process subarrays of increasing length
    for(int len = 1; len <= n; len++){
        cout << "\n--- Processing Length " << len << " ---" << endl;
        
        for(int i = 0; i <= n-len; i++){
            int j = i+len-1;
            cout << "\nRange [" << i << ", " << j << "]:" << endl;

            long long minL = INF;
            long long minR = INF;
            int bestRoot = -1;

            long long sum_ij = prefix[j+1] - prefix[i];
            cout << "  Total sum in range: " << sum_ij << endl;

            // Try each possible root
            for(int k = i; k <= j; k++){
                cout << "  Trying root k=" << k << " (position " << k+1 << "):" << endl;
                
                long long sum_left = (k>i) ? (prefix[k] - prefix[i]): 0;
                long long sum_right = (k<j) ? (prefix[j+1] - prefix[k+1]) : 0;
                
                cout << "    Left subtree sum: " << sum_left << endl;
                cout << "    Right subtree sum: " << sum_right << endl;

                long long pos = k+1;

                long long costL = pos * sum_left + ((k > i) ? dpR[i][k - 1] : 0);
                long long costR = -pos * sum_right + ((k < j) ? dpL[k + 1][j] : 0);
                
                cout << "    costL = " << pos << " * " << sum_left << " + ";
                if(k > i) cout << "dpR[" << i << "][" << k-1 << "](" << dpR[i][k-1] << ")";
                else cout << "0";
                cout << " = " << costL << endl;
                
                cout << "    costR = -" << pos << " * " << sum_right << " + ";
                if(k < j) cout << "dpL[" << k+1 << "][" << j << "](" << dpL[k+1][j] << ")";
                else cout << "0";
                cout << " = " << costR << endl;

                long long cost = costL + costR;
                cout << "    Combined cost: " << cost << endl;

                long long valL = pos * sum_ij + cost;
                cout << "    valL = " << pos << " * " << sum_ij << " + " << cost << " = " << valL << endl;
                
                if(valL < minL){
                    minL = valL;
                    bestRoot = k;
                    cout << "    *** New minimum for dpL! ***" << endl;
                }
                
                long long valR = -pos * sum_ij + cost;
                cout << "    valR = -" << pos << " * " << sum_ij << " + " << cost << " = " << valR << endl;
                
                if(valR < minR){
                    minR = valR;
                    cout << "    *** New minimum for dpR! ***" << endl;
                }
            }
            
            dpL[i][j] = minL;
            dpR[i][j] = minR;
            
            cout << "  FINAL: dpL[" << i << "][" << j << "] = " << minL << endl;
            cout << "  FINAL: dpR[" << i << "][" << j << "] = " << minR << endl;
            cout << "  Best root: " << bestRoot << " (position " << bestRoot+1 << ")" << endl;
        }   
    }

    cout << "\n=== Final Result ===" << endl;
    cout << "Optimal cost: dpL[0][" << n-1 << "] = " << dpL[0][n-1] << endl;
    
    return dpL[0][n-1];
}

long long solve(int i, int j, int p, int dir, long long* prefix){
    if(i > j) return 0;

    if(dp3[i][j][p][dir] != -1)  return dp3[i][j][p][dir];

    long long min_cost = INF;
    long long sum = prefix[j+1] - prefix[i];

    for(int k=i; k<=j; k++){
        long long pos = k+1;

        long long movement_cost = a * (abs(pos-p)) * sum;
        long long scan_cost = b*sum;
        long long reversal_cost = 0;

        bool right = (pos > p);

        if(p != 0){
            if(dir == 0 && !right)
                reversal_cost = c*sum;
            else if(dir == 1 && right)
                reversal_cost = c*sum;
        }

        int new_dir = right ? 0 : 1;
        long long ltree = solve(i, k-1, pos, new_dir, prefix);
        long long rtree = solve(k+1, j, pos, new_dir, prefix);

        long long total = movement_cost + scan_cost + reversal_cost + ltree + rtree;

        if(total < min_cost)
            min_cost = total;
    }
    return dp3[i][j][p][dir] = min_cost;
}

long long optimalBST3(long long* freq, int n){
    cin >> a >> b >> c;
    long long prefix[MAXN];

    memset(dp3,-1,sizeof(dp3));

    long long total_ret_cost = 0;
    for(int i = 0; i < n; i++){
        prefix[i+1] = prefix[i] + freq[i];
        total_ret_cost += (a * (long long)(i+1) * freq[i]);
    }

    long long cost = solve(0, n-1, 0, 0, prefix);
    long long finalCost = cost + total_ret_cost;

    return finalCost;

}

int main(){
    
    int type;
    while(cin >> type){        
        if(type<1 || type>3 )
            break;
        int n; cin >> n;
        long long freq[MAXN];
        for(int i=0; i<n; i++) cin >> freq[i];

        if(type == 1)
            cout << optimalBST(freq, n);
        else if(type == 2)
            cout << optimalBST2(freq, n);
        else if(type == 3)
            cout << optimalBST3(freq,n);

        cout << endl;
    }
    
    return 0;
}