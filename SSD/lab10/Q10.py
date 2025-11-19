def main():
    # Get the number of rounds from the user
    try:
        num_rounds = int(input("Enter number of rounds (2-5): "))
        if not 2 <= num_rounds <= 5:
            print("Error: Number of rounds must be between 2 and 5.")
            return
    except ValueError:
        print("Error: Please enter a valid integer.")
        return

    round_scores = []

    # --- Main loop for each round ---
    for round_number in range(1, num_rounds + 1):
        prompt = f"Round {round_number} - Enter 4 characters: "
        user_input = input(prompt)

        if len(user_input) != 4:
            print(f"Error in Round {round_number}: Please enter exactly 4 characters.")
            # We can either stop or allow the user to retry. For simplicity, we stop.
            return

        # === STAGE 1: Individual Round Processing ===
        current_round_total = 0
        for i, char in enumerate(user_input):
            points_for_char = 0
            position = i + 1  # 1-based position

            # Calculate points for letters and digits
            if char.isalpha():
                points_for_char = ord(char.upper()) - 64  # A=1, B=2, ...
            elif char.isdigit():
                points_for_char = int(char) * position

            # Apply position modifier
            if position % 2 != 0:  # Odd positions (1st, 3rd)
                points_for_char += 3
            else:  # Even positions (2nd, 4th)
                points_for_char += 7
            
            current_round_total += points_for_char

        # === STAGE 2: Round-to-Round Effects ===
        # Compare to previous round's score
        if round_number > 1 and current_round_total > round_scores[-1]:
            current_round_total = int(current_round_total * 1.5)

        # Check for divisibility by round number
        if current_round_total % round_number == 0:
            current_round_total += 20

        # Check if score contains the digit '7'
        if '7' in str(current_round_total):
            current_round_total -= 10
            
        # Store the final modified score for this round
        round_scores.append(current_round_total)

    # --- All rounds are now processed. Begin final analysis. ---

    # === STAGE 3: Cross-Round Analysis ===
    average_score = sum(round_scores) // len(round_scores)
    above_average_count = 0
    for score in round_scores:
        if score > average_score:
            above_average_count += 1

    # === STAGE 4: Final Calculation ===
    base_score = sum(round_scores)
    final_score = base_score

    # Apply multiplier based on above-average rounds
    if above_average_count <= 1:
        final_score = int(final_score * 0.9)
    elif 2 <= above_average_count <= 3:
        final_score = int(final_score * 1.1)
    else:  # 4 or more
        final_score = int(final_score * 1.3)

    # Apply palindrome bonus to the original base score
    if str(base_score) == str(base_score)[::-1]:
        final_score += 50
        
    # --- Print all the final outputs ---
    print("Processing Results:")
    for i, score in enumerate(round_scores):
        print(f"Round {i + 1} Score: {score}")
    
    print(f"Above Average Rounds: {above_average_count}")
    print(f"Final Score: {final_score}")


# Standard entry point for the script
if __name__ == "__main__":
    main()