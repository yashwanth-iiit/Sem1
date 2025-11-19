def main():
    user_input = input("Enter 5 characters: ")

    # Validate the input length
    if len(user_input) != 5:
        print("Error: Input must be exactly 5 characters long.")
        return # Exit the program if input is invalid

    total_score = 0

    # Process each character in the input string
    for i, char in enumerate(user_input):
        points_for_char = 0
        position = i + 1 # Use 1-based indexing for rules

        # Rule 1: Basic Points
        if char.isalpha():
            # For letters, points are based on alphabet position (A=1, Z=26)
            points_for_char = ord(char.upper()) - 64
        elif char.isdigit():
            # For digits, points are the digit's value multiplied by 3
            points_for_char = int(char) * 3
        
        # Rule 2: Position Bonus
        if position % 2 != 0: # Odd positions (1st, 3rd, 5th)
            points_for_char += 5
        else: # Even positions (2nd, 4th)
            points_for_char += 10
            
        # Add the points for this character to the total score
        total_score += points_for_char

    # Rule 3: Special Rule applied to the total score
    if total_score % 2 == 0: # If the total score is even
        # Multiply by 1.2 using integer division
        total_score = int(total_score * 1.2)
    else: # If the total score is odd
        total_score += 15

    # Print the final result in the specified format
    print(f"Final Score: {total_score}")

# Standard entry point for the script
if __name__ == "__main__":
    main()