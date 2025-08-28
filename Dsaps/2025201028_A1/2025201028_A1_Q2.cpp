#include <iostream>
#include <vector>
#include <string>

using namespace std;

//Declaring a trie
class Trie {
public:
    Trie* children[26];
    bool present;

    Trie(){
        present = false;
        for(int i=0; i<26;i++)
            children[i] = nullptr;
    }
};

//Insert string to Trie
void insert(Trie* root, string& s){
    Trie* cur = root;
    for(char ch : s){
        if(cur->children[ch-'a'] == nullptr){
            Trie* node = new Trie();
            cur->children[ch-'a'] = node;
        }
        cur = cur->children[ch-'a'];
    }
    cur->present = true; 
}

//Check if the word is present in the trie
bool spellCheck(Trie* root, string& s){
    if(root == nullptr)
        return false;
    
    Trie* cur = root;

    for(char ch : s){
        if(cur->children[ch-'a'] == nullptr)
            return false;
        
        cur = cur->children[ch-'a'];
    }
    return cur->present;
}

//Helper function for autoComplete function
void dfs(Trie* root, string s, vector<string>& ans){
    if(root->present)
        ans.push_back(s);

    for(int i=0;i<26;i++){
        if(root->children[i] != nullptr)
            dfs(root->children[i], s+(char)(i+'a'), ans);
    }
}

//Tries to autoComplete the given word/prefix
vector<string> autoComplete(Trie* root, string s){
    Trie* cur = root;
    string prefix = s;
    vector<string> ans;
    for(char ch : s){
        if(cur->children[ch-'a'] == nullptr)
            return ans;
        cur = cur->children[ch-'a'];
    }
    
    dfs(cur, s, ans);

    return ans;
}

//Helper function for autoCorrecting word within edit_distance of 3
void find(Trie *root, string c, vector<int> prev, string s, vector<string>& ans, int edit_dist){
    int n = (int)s.size();
    int k = (int)c.size();
    vector<int> cur(n+1,0);
    cur[0] = prev[0]+1;

    for(int i=1;i<=n; i++){
        int ins = cur[i-1]+1;
        int del = prev[i]+1;
        int rep = 0;
        if(c[k-1] == s[i-1]){
            rep = prev[i-1];
        }
        else{
            rep = prev[i-1]+1;
        }
        int findm1 = (ins < del) ? ins : del;
        int findm2 = (rep < findm1) ? rep : findm1;
        cur[i] = findm2;
    }
    if(cur[n] <= edit_dist && root->present == true)
        ans.push_back(c);
    
    bool chk = false;

    for(int i=0;i<=n; i++){
        if(cur[i]<=edit_dist){
            chk = true;
            break;
        }
    }

   
    if(chk == true)
        for(int j=0;j<26; j++){
            if(root->children[j] != nullptr){
                string x(1, (char)(j+'a'));
                find(root->children[j], c+x, cur, s, ans, edit_dist);
            }   
        } 
}


vector<string> autoCorrect(Trie *root, string s){

    vector<string> ans;
    int n = s.size();
    vector<int> prev(n+1,0);
    for(int i=0;i<=n; i++) prev[i] = i;
    for(int i=0; i<26; i++){
        if(root->children[i] != nullptr){
            string c(1, char(i+'a'));
            find(root->children[i], c, prev, s, ans, 3);
        }
    }
    return ans;
}

int main(){
    int n,q;
    cin >> n >> q;
    Trie* root = new Trie();
    for(int i=0;i<n;i++){
        string s;
        cin>>s;
        insert(root,s);
    }
    while(q--){
        int mode; 
        string x; 
        cin >> mode >> x;

        if(mode == 1){
            cout << spellCheck(root, x)<<endl;
        }
        else if(mode == 2){
            vector<string> ans = autoComplete(root, x);
            cout<<ans.size()<<endl;
            for(auto a : ans)
                cout<<a<<endl;
        }
        else if(mode == 3){
            vector<string> ans = autoCorrect(root, x);
            cout<<ans.size()<<endl;
            for(auto a : ans)
                cout<<a<<endl;
        }
        else{
            cout<<"Mode should be 1,2 or 3"<<endl;
        }
    }
    return 0;
}