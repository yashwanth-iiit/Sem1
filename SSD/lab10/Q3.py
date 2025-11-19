import random
import os

def main():
    print("How many numbers do you want to memorize (between 3 and 5):")
    count = int(input())
    if count < 3 or count > 5:
        print("Invalid input. Please enter a number between 3 and 5.")
        return

    numbers = [0]*count
    print("Remember these numbers:")

    for i in range(count):
        numbers[i] = random.randint(1,9)
        print(numbers[i])
    
    print("(Press Enter when ready to continue...)")
    input()
    
    if(os.name == 'nt'):
        os.system('cls')
    else:
        os.system('clear')
    
    wrong = 0
    print("Now enter the numbers in the same order:")
    for i in range(count):
        print(f"Enter number {i+1}:")
        user_input = int(input())
        if user_input != numbers[i]:
            wrong += 1

    if wrong == 0:
        print("Correct! You have a great memory!")
    else:
        print(f"Oops! You remembered {count - wrong} out of {count} correctly!")

if __name__ == "__main__":
    main()