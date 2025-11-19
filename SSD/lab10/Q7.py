def main():
    print("Enter 10 moves for Player A (1-6), separated by spaces:")
    moves_a = list(map(int, input().split()))
    print("Enter 10 moves for Player B (1-6), separated by spaces:")
    moves_b = list(map(int, input().split()))

    total_score = 0

    for i in range(10):
        a = moves_a[i]
        b = moves_b[i]

        total_score += a

        if(a < b):
            total_score -= b
        elif(a == b):
            total_score += a

    print("The final numeric score after all 10 rounds:", total_score)



if __name__ == "__main__":
    main()