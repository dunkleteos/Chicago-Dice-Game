# Chicago-Dice-Game
simple Chicago Dice Game in c

This program is a simulation of the Chicago Dice Game, played between a user and the computer. The game consists of multiple rounds where the objective is to roll a specific target sum for each round.

Technical Implementation & Logic:
Loop Structure (Pre-test): I utilized while and for loops throughout the project. These are pre-test loops, meaning the condition is evaluated before the loop body executes. This ensures that invalid inputs (like incorrect round numbers) are filtered out immediately and game rules are strictly followed.

Determining the Starter (decide function): To ensure fairness, the program starts by rolling dice for both players. The player with the higher sum starts the game. If the sums are equal, the dice are re-rolled automatically until a leader is determined.

AI Strategy (play_computer): The computer follows a basic strategy: if the current roll sum is exactly one less than the target (target - 1), it takes the risk and re-rolls (up to 2 additional times) to try and hit the target.

User Interaction (play_user): The user is shown their current dice and score. They have the choice to "Push their luck" by re-rolling. If they re-roll and hit the target, their score increases; however, if they fail to hit the target on a re-roll, their score for that specific round becomes zero.

Data Types & Scoring: All scores and dice values are handled using the int data type. Since the game relies on whole numbers (1–6 per die) and scores are based on the target value, floating-point numbers are not required.

Input Validation: The program includes robust error handling. If a user enters an invalid number of rounds (outside the 1–11 range) or an invalid character during their turn (not Y or N), the program prompts them to try again until a valid input is received.
