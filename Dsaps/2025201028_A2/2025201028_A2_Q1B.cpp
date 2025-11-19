#include <iostream>
#include <random>
#include <cmath>
#include <string>

using namespace std;

template <typename T>
class deque{
    private :
        T *arr;
        int front_, sz, cap;

        int get_index(int i){
            return (front_ + i) % cap;
        }
    
    public :
        //1
        deque(){
            arr = nullptr;
            front_ = 0, sz = 0, cap = 0;
        }

        //2 and 3
        deque(int n, T x = T()){
            cap = (n == 0) ? 1 : n;
            arr = new T[cap];
            front_ = 0, sz = n;
            for(int i=0; i<n; i++) arr[i] = x;
        }

        ~deque(){
            delete[] arr;
        }

        void resizearr(int new_cap){
            T *arr1 = new T[new_cap];
            for(int i=0; i<sz; i++)
                arr1[i] = arr[get_index(i)];
            delete[] arr;
            arr = arr1;
            cap = new_cap;
            front_ = 0;
        }

        //4
        void push_back(T x){
            if(sz == cap){
                resizearr(cap == 0 ? 1 : cap*2);
            }
            
            arr[get_index(sz)] = x;
            sz++;
        }


        //5
        void pop_back(){
            if(sz == 0) return;
            sz--;
        }

        //6
        void push_front(T x){
            if(sz == cap){
                resizearr(cap == 0 ? 1 : cap*2);
            }
            front_ = (front_ - 1 + cap) % cap;
            arr[front_] = x;
            sz++;
        }

        //7
        void pop_front(){
            if(sz == 0) return;
            front_ = (front_ + 1) % cap;
            sz--;
        }

        //8
        T front(){ return (sz > 0) ? arr[front_]:T();}

        //9
        T back(){ return (sz >0) ? arr[get_index(sz-1)]:T();}

        //10
        T& operator[](int idx){
            if(idx < 0) idx += sz;

            static T def;
            if(idx < 0 || idx >= sz)
                return def;
            
            return arr[get_index(idx)];
        }

        //11
        bool empty(){ return (sz == 0);}

        //12
        int size(){ return sz;}


        //13 and 14
        void resize(int n, T d = T()){
            if(n < sz){
                sz = n;
                return;
            }
            
            if(n > cap){
                int newcap = (cap == 0) ? 1 : cap;
                while(newcap < n) newcap *= 2;
                resizearr(newcap);
            }

            for(int i = sz; i < n; i++){
                arr[get_index(i)] = d;
            }
            sz = n;
        }

        //15
        void reserve(int n){
            if(n<=cap) return;
            resizearr(n);
        }

        //16
        void shrink_to_fit(){
            if(sz==cap) return;
            resizearr(sz);
        }

        //17
        void clear(){ front_ = 0, sz = 0;}

        //18
        int capacity(){ return cap; }
};

template <typename T>
class randomQueue{
    deque<T> dq;
    public :
        void enqueue(T x){
            dq.push_back(x);
        }

        T dequeue(){
            if(dq.empty()){
                cout << "Queue is empty" << endl;
                return T();
            }
            random_device rd;
            mt19937 gen(rd());
            uniform_int_distribution<> dist(0,dq.size()-1);

            int r = dist(gen);
            T temp = dq[r];
            dq[r] = dq[dq.size()-1];
            dq.pop_back();
            return temp;
        }

        T sample(){
            if(dq.empty()){
                cout << "Queue is empty" << endl;
                return T();
            }
            random_device rd;
            mt19937 gen(rd());
            uniform_int_distribution<> dist(0,dq.size()-1);

            int r = dist(gen);
            return dq[r];
        }

};

template <typename T>
void running_for_data_type(){
    
    randomQueue<T> rq;

    while(1){
        cout << "\n1. Enqueue\n2. Dequeue\n3. Sample\nPick any option or 0 to quit\n";
        int t; cin >> t;
        if(t == 0) break;
        else if(t == 1){
            cout << "Enter element to enqueue : ";
            T x; cin >> x;
            rq.enqueue(x);
        }
        else if(t == 2) cout << "Dequeued : " << rq.dequeue();
        else if(t == 3) cout << "Sample : " << rq.sample();
        else            cout << "Choices available - 0,1,2,3 only!!!";
        cout << endl;
    }
}

int main(){
    cout << "Enter your data type choice : " << endl;
    cout << "1.Integer\n2.String\n3.Double\n4.Char\n";

    int choice; cin >> choice;

    if(choice == 1){
        running_for_data_type<int>();
    }
    else if(choice == 2){
        running_for_data_type<string>();
    }
    else if(choice == 3){
        running_for_data_type<double>();
    }
    else if(choice == 4){
        running_for_data_type<char>();
    }
    else{
        cout << "Choices available - 1,2,3,4 only!!!";
    }

    return 0;
}