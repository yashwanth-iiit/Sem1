import argparse
# --------------------------
# c) Hourglass pattern (centered)
# --------------------------
def pattern_c(n):
    """
    Generates a centered hourglass pattern of stars.

    Args:
        n (int): The number of rows in the upper half of the hourglass.
    """
    ll = []
    for i in range(n):
        s = [" "] * (2*n - 1)
        if i == 0:
            for j in range(2*n - 1):
                s[j] = "*"
        else:
            s[i] = "*"
            s[-(i+1)] = "*"
        print("".join(s))
        ll.append(s)
    
    for i in range(len(ll)) :
        if i == 0:
            continue
        print("".join(ll[len(ll)-1-i]))





# --------------------------
# Main Program
# --------------------------
if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="Generate an equilateral triangle pattern of stars.")
    parser.add_argument("n", type=int, help="The number of rows in the triangle.")
    args = parser.parse_args()
    n = args.n
    pattern_c(n)