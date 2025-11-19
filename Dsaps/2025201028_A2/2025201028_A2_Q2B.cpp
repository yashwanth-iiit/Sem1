#include <iostream>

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

void insertElt(int el, priority_queue &max_pq, priority_queue &min_pq){
    if(max_pq.empty() || el <= max_pq.top())
        max_pq.push(el);
    else
        min_pq.push(el);

    if(max_pq.size() > min_pq.size()+1){
        min_pq.push(max_pq.top());
        max_pq.pop();
    }
    if(min_pq.size() > max_pq.size()){
        max_pq.push(min_pq.top());
        min_pq.pop();
    }
}

double findMedian(priority_queue &max_pq, priority_queue &min_pq, int* removeElts = nullptr){

    while(!max_pq.empty() && removeElts != nullptr && removeElts[max_pq.top()] > 0){
        removeElts[max_pq.top()]--;
        max_pq.pop();
    }

    while(!min_pq.empty() && removeElts != nullptr && removeElts[min_pq.top()] > 0){
        removeElts[min_pq.top()]--;
        min_pq.pop();
    }

    while(max_pq.size() > min_pq.size()+1){
        min_pq.push(max_pq.top());
        max_pq.pop();
    }
    while(min_pq.size() > max_pq.size()){
        max_pq.push(min_pq.top());
        min_pq.pop();
    }

    double median = 0.0;
    if(max_pq.size() == min_pq.size())
        median = ((double)max_pq.top() + (double)min_pq.top())/2.0;
    else
        median = max_pq.size() > min_pq.size() ? max_pq.top() : min_pq.top();
    return median;
}

int main(){

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n,d; cin >> n >> d;
    int *sales = new int[n];

    priority_queue max_pq(n), max_pq_window(d+1);
    priority_queue min_pq(n,true), min_pq_window(d+1,true);

    int* removeElts = new int[100001]{0};

    int result = 0;
    
    for(int i = 0; i < n; i++){
        cin >> sales[i];

        if(i >= d){
            double medianFull = findMedian(max_pq, min_pq);
            double medianWindow = findMedian(max_pq_window, min_pq_window, removeElts);

            if(medianFull + medianWindow <= sales[i])
                result++;
        }

        insertElt(sales[i], max_pq_window, min_pq_window);
        insertElt(sales[i], max_pq, min_pq);

        if(i >= d){
            removeElts[sales[i-d]]++;
        }
    }

    cout << result << endl;

    delete[] sales;
    delete[] removeElts;

    return 0;
}