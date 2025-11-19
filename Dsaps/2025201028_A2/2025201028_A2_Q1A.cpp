#include <iostream>
#include <random>
#include <cmath>
#include <string>
#include <iomanip>

using namespace std;

class Complex {
   private:
    double x = 0.0;
    double y = 0.0;

   public:
    friend ostream& operator<<(ostream& output, const Complex& D)
    {
        output << D.x << "i + " << D.y << "j";
        return output;
    }
    friend istream& operator>>(istream& input, Complex& D)
    {
        input >> D.x >> D.y;
        return input;
    }
};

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

        //copy constructor
        deque(const deque &d){
            arr = new T[d.cap];
            cap = d.cap;
            front_ = d.front_;
            sz = d.sz;
            for(int i=0; i<cap; i++)
                arr[i] = d.arr[i];
        }

        //Assignment operator
        deque& operator=(const deque &d){
            if(this == &d) return *this;
            delete[] arr;
            arr = new T[d.cap];
            cap = d.cap;
            front_ = d.front_;
            sz = d.sz;
            for(int i=0; i<cap; i++)
                arr[i] = d.arr[i];
            return *this;
        }

        ~deque(){
            delete[] arr;
        }

        void resizearr(int new_cap){
            if(new_cap <= 0) {
                delete[] arr;
                arr = nullptr;
                cap = 0;
                front_ = 0;
                return;
            }
            
            T *arr1 = new T[new_cap];
            for(int i=0; i<sz; i++)
                arr1[i] = arr[get_index(i)];
            delete[] arr;
            arr = arr1;
            cap = new_cap;
            front_ = 0;
        }

        //4
        bool push_back(T x){
            if(sz == cap){
                resizearr(cap == 0 ? 1 : cap*2);
            }
            //if(sz == cap) return false;
            
            arr[get_index(sz)] = x;
            sz++;
            return true;
        }

        //5
        bool pop_back(){
            if(sz == 0) return false;
            sz--;
            return true;
        }

        //6
        bool push_front(T x){
            if(sz == cap){
                resizearr(cap == 0 ? 1 : cap*2);
            }
            //if(sz == cap) return false;
            if(cap > 0)
                front_ = (front_ - 1 + cap) % cap;

            arr[front_] = x;
            sz++;
            return true;
        }

        //7
        bool pop_front(){
            if(sz == 0) return false;
            front_ = (front_ + 1) % cap;
            sz--;
            return true;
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
            if(sz == 0){
                delete[] arr;
                arr = nullptr;
                cap = 0;
                front_ = 0;
                return;
            }
            resizearr(sz);
        }

        //17
        void clear(){ front_ = 0, sz = 0;}

        //18
        int capacity(){ return cap; }
};


template <typename T>
void running_for_data_type(){

    deque<T> dq;

    //cout << "Initialize with constructors : 1. Default 2. Size only 3. Size and default value\n";
    int t; cin >> t;
    if(t != 1 && t!=2 && t!=3){
        //cout << "Choices available - 1,2,3 only!!!";
        return;
    }
    if(t == 2){
        //cout << "Enter size : ";
        int n; cin >> n;
        dq = deque<T>(n);
    }
    else if(t == 3){
        //cout << "Enter size and default value : ";
        int n; T x; cin >> n >> x;
        dq = deque<T>(n,x);
    }

    while(1){
        // cout    << "\n4. push_back"
        //         << "\n5. pop_back"
        //         << "\n6. push_front"
        //         << "\n7. pop_front"
        //         << "\n8. front"
        //         << "\n9. back"
        //         << "\n10. [] operator"
        //         << "\n11. empty"
        //         << "\n12. size"
        //         << "\n13. resize"
        //         << "\n14. resize(n,d)"
        //         << "\n15. reserve"
        //         << "\n16. shrink_to_fit"
        //         << "\n17. clear"
        //         << "\n18. capacity"
        //         << "\nPick any option or 0 to quit\n";

        int t; cin >> t;
        if(t == 0) break;
        else if(t == 4){
            // cout << "Enter element to push_back : ";
            T x; cin >> x;
            cout << boolalpha << dq.push_back(x);
        }
        else if(t == 5) cout << boolalpha << dq.pop_back();
        else if(t == 6){
            // cout << "Enter element to push_front : ";
            T x; cin >> x;
            cout << boolalpha << dq.push_front(x);
        }
        else if(t == 7) cout << boolalpha << dq.pop_front();
        else if(t == 8) cout << dq.front();
        else if(t == 9) cout << dq.back();
        else if(t == 10){
            //cout << "Enter index : ";
            int idx; cin >> idx;
            cout << dq[idx];
        }
        else if(t == 11) cout << boolalpha << (dq.empty());
        else if(t == 12) cout << dq.size() << endl;
        else if(t == 13){
            //cout << "Enter new size  : ";
            int n; cin >> n;
            dq.resize(n);
        }
        else if(t == 14){
            //cout << "Enter new size and default value : ";
            int n; T x; cin >> n >> x;
            dq.resize(n,x);
        }
        else if(t == 15){
            //cout << "Enter new capacity to reserve : ";
            int n; cin >> n;
            dq.reserve(n);
        }
        else if(t == 16) dq.shrink_to_fit();
        else if(t == 17) dq.clear();
        else if(t == 18) cout  << dq.capacity() << endl;
        //else             cout << "Choices available - 0 to 18 only!!!";
        //cout << endl;
    }
}

int main(){
    // cout << "Enter your data type choice : " << endl;
    // cout << "1.Integer\n2.String\n3.Double\n4.Char\n";

    // int choice; cin >> choice;
    // choice = 1;

    running_for_data_type<int>();

    // if(choice == 1){
    //     running_for_data_type<Complex>();
    // }
    // else if(choice == 2){
    //     running_for_data_type<string>();
    // }
    // else if(choice == 3){
    //     running_for_data_type<double>();
    // }
    // else if(choice == 4){
    //     running_for_data_type<char>();
    // }
    // else{
    //     //cout << "Choices available - 1,2,3,4 only!!!";
    // }

    return 0;
}