print("Enter a positive integer:")

num = int(input())

for i in range(1,num+1):
    if(i % 3 == 0 and i % 5 == 0):
        print("ThreeFive")
    elif(i % 3 == 0):
        print("Three")
    elif(i % 5 == 0):
        print("Five")
    else:
        print(i)