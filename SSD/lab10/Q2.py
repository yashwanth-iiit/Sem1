from math import sqrt

def isPrime(n):
    if n <= 1:
        return False
    if(n == 2):
        return True
    if(n>2 and n%2==0):
        return False
    for i in range(3, int(sqrt(n))+1, 2):
        if(n%i==0):
            return False
    return True
    


def main():
    print("Please enter the starting number of the range:")
    start = int(input())
    print("Please enter the ending number of the range:")
    end = int(input())

    print("Searching for mystical numbers...")
    print("------------------------------")

    for num in range(start, end + 1):
        flag = True
        sum = 0
        if(num % 2 == 1):
            flag = False
        if(flag == True):
            digits = [int(d) for d in str(num)]
            for i in range(len(digits) - 1):
                sum += digits[i]
                if(digits[i] >= digits[i + 1]):
                    flag = False
            sum += digits[-1]

        if(flag == True):
            if not isPrime(sum):
                flag = False

        if(flag):
            print(f"Mystical Number: {num} -> Digit Sum: {sum}")

if __name__ == "__main__":
    main()



    