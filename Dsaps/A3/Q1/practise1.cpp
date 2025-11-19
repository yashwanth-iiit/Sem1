#include <iostream>
#include <string>

using namespace std;

class BigInt{
    private:
        string num;

        string removeLeadingZeros(string s){
            size_t pos = s.find_first_not_of("0");
            if(pos == string::npos) return "0";
            return s.substr(pos);
        }

        int compare(string a, string b) {
            if(a.length() > b.length()) return 1;
            if(a.length() < b.length()) return -1;
            return a.compare(b);
        }

    public:
        BigInt() : num("0") {}
        BigInt(string s) : num(s) {}
        BigInt(long long n) : num(to_string(n)) {}

        string getString() const {return num;}

        //Arithmetic + operation
        BigInt operator+(const BigInt& other) {
            string a = num, b = other.num;
            string result = "";
            int carry = 0;
            int i = a.length()-1, j = b.length()-1;

            while(i >= 0 || j >= 0 || carry) {
                int sum = carry;
                if(i >= 0) sum += (a[i--] - '0');
                if(j >= 0) sum += (b[j--] - '0');
                result = char('0' + sum % 10) + result;
                carry = sum / 10;
            }
            return BigInt(result);
        }

        //Subtraction (assumes a>=b)
        BigInt operator-(const BigInt& other) {
            string a = num, b = other.num;
            string result = "";
            int borrow = 0;
            int i = a.length() - 1, j = b.length() - 1;

            while(i >= 0) {
                int diff = (a[i--] - '0') - borrow;
                if (j >= 0) diff -= (b[j--] - '0');

                if (diff < 0) {
                    diff += 10;
                    borrow = 1;
                } else {
                    borrow = 0;
                }
                result = char('0' + diff) + result;
            }

            return BigInt(removeLeadingZeros(result));
        }

        //Arithmetic * operation
        BigInt operator*(const BigInt& other) {
            string a = num, b = other.num;
            int n = a.length(), m = b.length();
            string result(n + m, '0');

            for (int i = n - 1; i >= 0; i--) {
                for (int j = m - 1; j >= 0; j--) {
                    int prod = (a[i] - '0') * (b[j] - '0') + (result[i + j + 1] - '0');
                    result[i + j + 1] = '0' + prod % 10;
                    result[i + j] += prod / 10;
                }
            }

            return BigInt(removeLeadingZeros(result));
        }

        //Arithmetic / operation
        BigInt operator/(const BigInt& other) {
            if(other.num == "0") return BigInt("0");
            if(compare(num, other.num) < 0) return BigInt("0");

            string dividend = num;
            string divisor = other.num;
            string quotient = "";
            string current = "";

            for (char digit: dividend) {
                current += digit;
                current = removeLeadingZeros(current);

                int count = 0;
                while (compare(current, divisor) >= 0) {
                    BigInt temp = BigInt(current) - BigInt(divisor);
                    current = temp.getString();
                    count++;
                }
                quotient += to_string(count);    
            }
            
            return BigInt(removeLeadingZeros(quotient));
        }

        BigInt power(long long exp) {
            if (exp == 0) return BigInt("1");
            if (exp == 1) return *this;

            BigInt result("1");
            BigInt base = *this;

            while(exp > 0) {
                if (exp%2 == 1) {
                    result = result * base;
                }
                base = base * base;
                exp /= 2;
            }

            return result;
        }

        BigInt operator%(const BigInt& other) {
            BigInt quotient = *this / other;
            BigInt product = quotient * other;
            return *this-product;
        }

        static BigInt gcd(BigInt a, BigInt b) {
            while (b.num != "0") {
                BigInt temp = b;
                b = a % b;
                a = temp;
            }
            return a;
        }

        static int compare_static(const BigInt& a, const BigInt& b) {
            if (a.num.length() > b.num.length()) return 1;
            if (a.num.length() < b.num.length()) return -1;
            return a.num.compare(b.num);
        }

        static BigInt factorial(BigInt n) {
            BigInt result("1");
            BigInt i("2");
            BigInt one("1");

            while (BigInt::compare_static(i, n) <= 0) {
                result = result * i;
                i = i + one;
            }

            return result;
        }

        static BigInt evaluateExpression(string expr) {
            string numStr = "";
            string numbers[1500];
            char operators[1500];
            int numCount = 0, opCount = 0;

            for(size_t i = 0; i < expr.length(); i++) {
                if (expr[i] == ' ')
                    continue;
                if (isdigit(expr[i]))
                    numStr += expr[i];
                else{
                    numbers[numCount++] = numStr;
                    operators[opCount++] = expr[i];
                    numStr = "";
                }
            }
            numbers[numCount++] = numStr;

            //1st Pass for * and /
            for (int i = 0; i < opCount; i++) {
                if (operators[i] == 'x' || operators[i] == '/'){
                    BigInt left(numbers[i]);
                    BigInt right(numbers[i+1]);
                    BigInt result;

                    if (operators[i] == 'x') {
                        result = left * right;
                    } else {
                        result = left / right;
                    }

                    numbers[i] = result.getString();

                    for (int j = i + 1; j < numCount - 1; j++) {
                        numbers[j] = numbers[j + 1];
                    }
                    for (int j = i; j < opCount - 1; j++) {
                        operators[j] = operators[j + 1];
                    }

                    numCount--;
                    opCount--;
                    i--;
                }
            }

            //2nd Pass - for + and -
            BigInt result(numbers[0]);
            for (int i = 0; i < opCount; i++) {
                BigInt operand(numbers[i + 1]);
                if (operators[i] == '+') {
                    result = result + operand;
                } else if (operators[i] == '-') {
                    result = result - operand;
                }
            }

            return result;
        }
};

int main() {
    ios_base :: sync_with_stdio(false);
    cin.tie(0);

    int type;
    cin >> type;
    cin.ignore();

    if (type == 1) {
        //Arithmetic exp
        string expr;
        getline(cin, expr);
        BigInt result = BigInt::evaluateExpression(expr);
        cout << result.getString() << endl;
    } else if (type == 2) {
        //Exponentiation
        string base;
        long long exp;
        cin >> base >> exp;
        BigInt b(base);
        BigInt result = b.power(exp);
        cout << result.getString() << endl;
    } else if (type == 3) {
        //GCD
        string num1, num2;
        cin >> num1 >> num2;
        BigInt a(num1), b(num2);
        BigInt result = BigInt::gcd(a,b);
        cout << result.getString() << endl;
    } else if (type == 4) {
        string num;
        cin >> num;
        BigInt n(num);
        BigInt result = BigInt::factorial(n);
        cout << result.getString() << endl;
    }

    return 0;
}