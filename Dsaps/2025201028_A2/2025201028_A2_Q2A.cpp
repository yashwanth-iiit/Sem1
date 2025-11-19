#include <iostream>
#include <algorithm>

using namespace std;

class priority_queue{
    
    private : 
        int *arr;
        int sz, capacity;
        bool isMinHeap;

        int parent(int x){ return (x-1)/2; }    
        int left(int x){ return (x*2)+1; }
        int right(int x){ return (x*2)+2; }

        void heapify(int x){
            int l = left(x);
            int r = right(x);
            int large = x;
            
            if(l < sz && arr[l] > arr[large])
                large = l;
            if(r < sz && arr[r] > arr[large])
                large = r;
            
            if(large != x){
                swap(arr[large], arr[x]);
                heapify(large);
            }
        }

    public :
        priority_queue(int n=0,bool flag = false){
            sz = 0;
            capacity = n;
            if(n > 0)
                arr = new int[capacity];
            else
                arr = nullptr;
            isMinHeap = flag;
        }

        ~priority_queue(){ 
            delete[] arr;
        }

        int size(){ return sz; }

        void push(int el){
            if(isMinHeap) el = -el;

            if(sz == capacity){
                int new_capacity = (capacity == 0) ? 1 : capacity*2;
                int *new_arr = new int[new_capacity];
                for(int i = 0; i < sz; i++)
                    new_arr[i] = arr[i];
                delete[] arr;
                arr = new_arr;
                capacity = new_capacity;
            }

            arr[sz] = el;
            int i = sz;
            sz++;

            while(i != 0 && arr[parent(i)] < arr[i]){
                swap(arr[i], arr[parent(i)]);
                i = parent(i);
            }
        }

        int top(){
            if(sz == 0) {
                cout << "Heap is empty\n";
                return -1;
            }
            return (isMinHeap) ? -arr[0]:arr[0]; 
        }

        void pop(){
            if(sz == 0) return;
            if(sz == 1){
                sz = 0;
                return;
            }
            arr[0] = arr[sz-1];
            sz--;
            heapify(0);
    
        }

        bool empty(){ return sz == 0; }

};



int main(){

    ios_base::sync_with_stdio(false);

    bool isMinHeap;
    cout << "Choose heap type: 0 for Max Heap, 1 for Min Heap: ";
    cin >> isMinHeap;
    priority_queue pq(0, isMinHeap);

    int choice;
    do {
        cout << "\n--- Heap Menu ---\n";
        cout << "1. Push element\n";
        cout << "2. Pop element\n";
        cout << "3. Display top\n";
        cout << "4. Display size\n";
        cout << "5. Check if empty\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                int el;
                cout << "Enter element: ";
                cin >> el;
                pq.push(el);
                cout << "Pushed " << el << endl;
                break;
            }
            case 2: {
                if (!pq.empty()) {
                    int topVal = pq.top();
                    pq.pop();
                    cout << "Popped " << topVal << endl;
                } else {
                    cout << "Heap is empty, cannot pop\n";
                }
                break;
            }
            case 3: {
                int topVal = pq.top();
                if (topVal != -1) {
                    cout << "Top element: " << topVal << endl;
                }
                break;
            }
            case 4: {
                cout << "Size: " << pq.size() << endl;
                break;
            }
            case 5: {
                cout << "Empty: " << (pq.empty() ? "Yes" : "No") << endl;
                break;
            }
            case 6: {
                cout << "Exiting...\n";
                break;
            }
            default: {
                cout << "Invalid choice\n";
            }
        }
    } while (choice != 6);

    return 0;
}