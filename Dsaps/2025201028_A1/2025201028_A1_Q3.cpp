#include <iostream>

using namespace std;

struct Node{
    int key,val,h;
    Node *l,*r;
    Node(int k, int v) : key(k), val(v), h(1), l(nullptr), r(nullptr){}
};

int height(Node *n) { return n ? n->h:0;}

int balancefactor(Node *n)  { return n ? height(n->l) - height(n->r) : 0;}

void updateHeight(Node *n)  { if(n) n->h = 1+max(height(n->l), height(n->r));}

Node* rotR(Node *y){
    Node *x = y->l, *z = x->r;
    x->r = y;
    y->l = z;
    updateHeight(y);
    updateHeight(x);
    return x;
}

Node* rotL(Node *y){
    Node *x = y->r, *z = x->l;
    x->l = y;
    y->r = z;
    updateHeight(y);
    updateHeight(x);
    return x;
}

Node* add(Node *root, int key, int val){
    if(!root) return new Node(key, val);

    if(key < root->key) 
        root->l = add(root->l, key, val);
    else if(key > root->key) 
        root->r = add(root->r, key, val);
    else{
        root->val = val;
        return root;
    }

    updateHeight(root);
    int bf = balancefactor(root);

    if(bf > 1){
        if(key < root->l->key) return rotR(root);
        else if(key > root->l->key){
            root->l = rotL(root->l);
            return rotR(root);
        }
    }
    else if(bf < -1){
        if(key > root->r->key) return rotL(root);
        else if(key < root->r->key){
            root->r = rotR(root->r);
            return rotL(root);
        }
    }
    return root;
}

Node* lower_bound(Node *root, int key){
    Node *ans = nullptr;
    while(root){
        if(key <= root->key){
            ans = root;
            root = root->l;
        }
        else
            root = root->r;
    }
    return ans;
}

int getHeightAt(Node *root, int k){
    int ans = 0;
    while(root){
        if(k < root->key)
            root = root->l;
        else{
            ans = root->val;
            root = root->r;
        }
    }
    return ans;
}

void updateRange(Node *root, int xl, int xr, int hr){
    if(!root) return;
    if(xr <= root->key)
        updateRange(root->l, xl, xr, hr);
    else if(xl > root->key)
        updateRange(root->r, xl, xr, hr);
    else{
        if(root-> val < hr)
            root->val = hr;
        updateRange(root->r, xl,xr, hr);
        updateRange(root->l, xl,xr,hr);
    }
    
}

void inorderPrint(Node *root, int& prevH){
    if(!root) return;
    inorderPrint(root->l, prevH);
    if(root->val != prevH){
        cout<<root->key<<" "<<root->val<<"\n";
        prevH = root->val;
    }
    inorderPrint(root->r, prevH);
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int q; cin>>q;
    Node *root = nullptr;
    while(q--){
        int mode; cin>>mode;
        if(mode == 0){
            int xl, xr, hr;
            cin >> xl >> xr >> hr;
            int leftH = getHeightAt(root, xl);
            int rightH = getHeightAt(root, xr);

            Node *l = lower_bound(root, xl); 
            Node *r = lower_bound(root, xr);

            if(!l || l->key != xl){
                root = add(root, xl,leftH);
            }
            if(!r || r->key != xr){
                root = add(root, xr, rightH);
            }

            updateRange(root, xl, xr, hr);
        }
        else{
            int prevH = -1;
            inorderPrint(root, prevH);
        }
    }
    return 0;
}