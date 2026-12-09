# CIS204-ai-research

Joseph Sigona
12/5/26
Final Project - Part 1

Your README.md must answer the following questions. Please include both the questions and the answers in your submission.
1. **Program Purpose**
   * **Identify a problem that will be solved by your program?**
      - In online chess, a player's skill level is represented by a rating known as "Elo" from websites like Chess.com or lichess.org. Winning an online game on the aforementioned websites will increase a player's elo rating, and adversely, losing a game will decrease a player's elo rating.   
      - One problem players practicing in an amateur setting may face is that playing games in-person is not recorded by these websites typically, and as such does not have an impact on their elo rating. This program is designed to simulate how the elo ratings of two players would change following a game played between them and simulate an offline elo system.
      - Outside of just in-person amateur games/tournaments, this program can also simply be used by any user to simulate elo ratings between any two players to see how a win/loss may affect them both.

   * **What will someone use your program to do?**
      - Tournament organizers, chess enthusiasts, or any user wanting to know how a chess player's elo rating will be altered after a game result will input the names and elo ratings of both players as well as the result of the match, and the program will output the new elo ratings based on the result.
      - Additionally, this program will store each each player's name, rating, and current win/loss/draw records to be displayed when that player is used in a simulated match, effectively hosting an offline elo system.

   * **How does your program solve this problem?**
      - The program will use a formula widely adopted within chess communities as the standard for calculating elo ratings to simulate the result of two players following a chess game.
      - To use this program, the user will input the name and elo rating of a player if they're not already in the system, after which they'll input which player won/loss, or if it was a draw. Following these inputs, the program will output the newly calculated elo ratings of each player and prompt the user to repeat or terminate the program.
      - The calculation(s) used for calculating a player's elo rating following a game consists of two formulas:
         - New Elo Rating Formula: 
            - newRating = oldRating + ratingMultiplier(gameResult - expectedAdjustment)
               - ratingMultiplier = Rating adjustment multiplier
               - gameResult = Game result (win/loss/draw)
                  - Win = 1
                  - Draw = 0.5
                  - Loss = 0
               - expectedAdjustment = Number 0-1 to determine the difference in player elo ratings (see formula below)
         - Expected Rating Adjustment Formula: 
            - expectedAdjustment =  1 / (1 + 10^((opponentPlayerRating - currentPlayerRating)/400))
      - This program will store the names and elo ratings of each newly added player in an expanding array, allowing a user to modify the info of a user if they already exist within the program.
2.**Input, Output, and Memory Management**
   * **What input(s) will a user need to provide?**
      - The user will input the name and rating of each player as well as the result of their match (win/loss/draw).
      - Following the completion of the program, they will input if they'd like to repeat the program or terminate it.

   * **What output is the program expected to generate?**
      - The output of the program will consist of each player's name, the match result, and both their previous and new elo rating adjustment as well as how much each of their rating was adjusted by.

   * **What variables will your program need to define?**

      - **User Inputs:**
         - **Player player** = Stores the player's name and initial elo rating
            - player.name = 64 character string array
            - player.rating = integer for current elo rating

      - **Internal variables:**
         - **Player \*players:** = Growing array containing all registered players
         - **int player1NewRating** = 1st player's new rating based on match result
         - **int player2NewRating** = 2nd player's new rating based on match result
         - **char winningPlayerName[64]** = Variable assigned either player1Name or player2Name to display the winner's name.
         - **int player1WinCount** = 1st player's stored amount of wins
         - **int player1DrawCount** = 1st player's stored amount of draws

      - **Temporary Math variables:**
         - **int currentPlayerRating** = Variable assigned either player1OldRating or player2OldRating, depending on which player's expected score is currently being calculated. This allows the same formula to be reused for both players without reversing the order of the ratings manually.
         - **int opponentPlayerRating** = Variable assigned either player1OldRating or player2OldRating, depending on which player's expected score is currently being calculated. This allows the same formula to be reused for both players without reversing the order of the ratings manually.
         - **const int ratingMultiplier** = Constant assigned with a number used to determine how much the rating adjustments are (default 32 per standard Elo Rating systems)
         - **double gameResult** = Variable used as a number in the formula: 1 for win, 0.5 for draw, 0 for loss.
         - **double newRating** = Used in math formula, the new rating calculated for the current player's elo rating calculation. Rounded to whole number after calculations.
         - **double oldRating** = Variable assigned with either player1OldRating or player2OldRating used in calculation. Rounded to whole number after calculations.
         - **double expectedAdjustment** = Used in math formula, Number between 0-1 approximating the gap in elo ratings of the two players.

   * **Identify which of your program's data will live on the stack and which data will live on the heap? Explain why.**
      - **Stack:** Local variables used for calculations and temporary operations will be on stack. Examples include player ratings, temporary variables, counters, and the number of players currently stored.

      - **Heap:** A dynamically allocated array of Player structs will live on the heap. This is because the number of players the user wants to store is not predetermined. Using dynamic memory allocation allows the array to grow as additional players are added.

   * **Estimate how many bytes your program will need to hold 10 records and 1,000 records. Show the arithmetic you used. You will check this estimate against the real numbers in Part 2.**
      - The amount of bytes used for each record is estimated as follows:
         - player1Name (char[64]): 64 bytes
         - player1OldRating (int): 4 bytes
         - player1NewRating (int): 4 bytes
         - player2Name (char[64]): 64 bytes
         - player2OldRating (int): 4 bytes
         - player2NewRating (int): 4 bytes
         - winningPlayer (char[64]): 64 bytes
         - **Total: 208 bytes**

         - To hold 10 records, the total size would be 208 x 10 bytes, which is 2080 bytes, or about 2.08 KB.
         - To hold 1000 records, the total size would be 208 x 1000 bytes, which is 208000 bytes, or about 208 KB.

3. **Functions Needed**
   * Example: `int addNumbers(int a, int b);`
   * **List 5-8 functions your program will require.**
      - **Calculate new rating:** `int calculateNewRating(int oldRating, double gameResult)`
      - **Calculate Expected Adjustment:** `double calculateExpectedAdjustment(int currentPlayerRating, int opponentPlayerRating)`
      - **Player Info Input**: `void getPlayerInfo(char player1Name[], char player2Name[], int *player1OldRating, int *player2OldRating)`
      - **Match Result Input**: `double getMatchResult(double matchResult)`
      - **Display Player Info:** `void displayPlayerInfo(char playerName[], int oldPlayerRating, int newPlayerRating)`
      - **Display Match Result:** `void displayMatchResult(double gameResult, char playerName[])`
      - **Sort and Display Players by Elo:** `void displayPlayersByElo(Player players[], int playerCount)`
      - **Sort and Display Players by Last Name:** ``displayPlayersByName(Player players[], int playerCount)``

   * **Mark which function changes a value through a pointer, which function searches or sorts your records and which function you will write yourself without AI.**
      - The function **getPlayerInfo()** will modify the inputted elo rating values through pointers

      - The output/display functions I will write myself without AI due to their simplicity, which are the following:
         - **displayPlayerInfo()**
         - **displayMatchResult()**

4. **Data Structures**
   * **Define a simple struct to use in your program.**
      -  Player struct storing each player's information:
         -  typedef struct {
               char name[64];
               int rating;
            } Player;
         - Using a growing array, we can store each player's rating instead of having to input it every time as originally planned, and using this can recall a player's information and then have it stored for use at a later time.
         - Typically the user is unsure of how many players will be within the program's list of players, so an expanding array is suitable for allowing the user to seamlessly input as many users as they would like.

   * This struct should represent the “object” of your program
   * Example: a Student struct might have members such as name, age, grade.
   * Your struct must have at least one string member (a char array) and at least one numeric member.
   * Your records will be stored in an array that grows as the user adds records. Explain why a growing array fits your program better than a fixed-size array. Then name one situation where a linked list would be the better choice.

5. File Responsibilities - The following files are required in your project submission. Describe the purpose and contents of each file.
   * **main.c** - Contains the main code and execution of all tasks. Handles providing the user with input and output, initializing player arrays, calls functions from helpers.c, and controls the program's memory.
   * **helpers.h** - Provides declarations and definitions shared between source files for the Player struct.
   * **helpers.c** - Contains all the supporting functions for handling player data.
   * The data file that your program saves records to and loads records from. Describe the format of one line in this file.
      - **players.txt** - Data file containing the existing records of all stored player names, elo ratings, and win/loss/draw records.

6. Test Plan - Write a table with at least 6 test cases that you will run in Part 2. Each row needs the input you will type, the output you expect and one sentence on why the case matters. Your table must include:
   * one case with normal input
      - **Input:** Adding a player using Player struct with info `player.name` = `John Smith` and `player.rating` = `1200`.
      - **Expected Output:** Player is added and populates in growing array of all existing players and can be used in match elo rating simulations.
      - **Why it matters:** Confirms that player registration and storing their data works correctly.
   * one case with a boundary value (for example zero or a very large number)
      - **Input:** Adding a player with an elo rating of `0`.
      - **Expected Output:** Program denies the input due to the lowest possible rating in standard Chess ratings being 100.
      - **Why it matters:** Ensures that there is proper boundary control for player inputs.
   * one case with invalid input (for example a letter typed where a number is expected)
      - **Input:** Entering characters instead of a numeric value for a player's rating info.
      - **Expected Output:** Displays an error message and prompts the user to try again.
      - **Why it matters:** Ensures invalid input is handled without crashing the program or allowing illegal info into stored arrays.
   * one case that views or searches the list while the list is empty
      - **Input:** Start the program without any saved players and select the search or display option.
      - **Expected Output:** Program displays a message such as `No players found`.
      - **Why it matters:** Ensures the program handles an empty array without errors or crashing.
   * one case that adds enough records to force the array to grow
      - **Input:** Add enough players exceeding the original array size.
      - **Expected Output:** All six players are successfully stored and can be displayed without error.
      - **Why it matters:** Ensures the array is capable of growing regardless of the current amount of existing users.
   * one case that quits the program, starts it again and confirms that the saved records were loaded
      - **Input:** Adding a player using Player struct with info `player.name` = `John Smith` and `player.rating` = `1200`, then closing and reopening the program and viewing a list of all existing players to confirm the data was saved.
      - **Expected Output:** The player is stored even after the program is closed with the correct info and no errors.
      - **Why it matters:** Confirms the data can be stored reliably and without error, ensures data is saved and written to the output file as intended.
7. Research Plan - Write a 250 words describing your strategy for using AI to help you to write the code for this project.

   - Due to the complex nature of this program, I will be primarily using AI to double check my work after I've drafted the original code, as I believe I will likely have overlooked plenty of small components and details. The primary goal of incorporating AI is to verify and confirm the stability of my code as opposed to writing it all in its entirety. 

   - I find it critical that I understand exactly how and why my program functions the way it does, and I feel as if I odd-load the work of writing the code onto an AI, I may lose some of the control and precision I would get writing it manually as I would have to spend longer trying to understand the AI's patterns and logic, versus already knowing my own organization very well.

   - Additionally, AI is very much prone to error and as such, having the AI write code would result in me having to double check all of its work and ensuring it didn't mess up, which is ironically what I don't want to do, as I want the inverse of the AI saving me debugging time by checking and providing feedback on my existing code.

   - In addition to double checking my work, I may also use the AI to develop rough outlines and plans on what larger components and building blocks may be necessary for this project. For example, generating a list of each larger component necessary for the larger program: A player info storage system, a match simulation system, a list sorting all existing players, etc.

   * In addition to your 250 words, include 3–5 prompts you might give the AI to help you generate your code.

   - Some prompts I may provide are as follows:
      - Double check the provided code snippet is stable and works fulfilling the following purpose:
         - **Purpose:** Stores and sorts all the existing player struct info by current Elo rating, with highest elo on the top, and lowest on the bottom. If no player data exists or the data is invalid/corrupted, displays an error message detailing the error(s).
         - `insert code snippet`
      - Display an approximate outline of all the components needed for a program capable of storing the name and elo ratings of individual chess players, and using stored data to simulate matches and the approximate gain/loss of elo based on the results. Display the outline in a numbered list format.
      - Based on my current code, provide feedback on any syntax, logic, or runtime errors and demonstrate how you may elect to write the code if you were given a prompt of generating a code fulfilling the same purpose of this.