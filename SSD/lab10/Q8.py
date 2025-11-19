def main():
    print("Enter chamber configuration (8 characters):")
    s = list(input().strip())

    print("=== Crystal Cavern Explorer ===")

    crystals = 0
    points = 0
    health = 100

    for i in range(8):
        x = "Chamber " + str(i+1) + " (" + s[i] + "): "
        print(x, end="")
        if s[i] == 'C':
            this_round_points = 15
            bonus = False
            multiplier = 1
            if i+1 == 2 or i+1 == 3 or i+1 == 5 or i+1 == 7:
                multiplier *= 2
                bonus = True
            if(crystals%2 == 0):
                multiplier *= 2
                bonus = True
            crystals += 1
            this_round_points *= multiplier
            points += this_round_points

            if(bonus):
                print("Found crystal! + ", this_round_points, " points (Bonus applied!)", sep="")
            else:
                print("Found crystal! + ", this_round_points, " points", sep="")
        elif s[i] == 'T':
            if(health % (i+1) == 0):
                health -= 10
                print(f"Hit trap! -10 health")
            else:
                health -= 20
                print(f"Hit trap! -20 health")
            if(health <= 0):
                points = 0
                break
        elif s[i] == 'E':
            health += 5
            if(health > 100):
                health = 100
            print("Empty chamber, resting... +5 health")
        else:
            print("Invalid character in configuration!")
            return
        
        if i == 7 and health > 0:
            print("Safe exit!")

    final_score = 0
    if(health <= 0):
        final_score = 0
    else:
        final_score = points + health//2

    print(f"Final Status: Health={health}, Crystals={crystals}, Crystal Points={points}\n Final Score:{final_score}")


if __name__ == "__main__":
    main()