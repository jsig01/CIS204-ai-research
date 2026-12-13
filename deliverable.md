- **1.) Why does it make sense to start writing your program this way? Why do C programs
separate declarations (in .h files) from implementations (in .c files)? What benefits
or organization advantages did you notice?**

    - It makes sense to begin with helpers.h because it serves as a "blueprint" for the rest of the program. helpers.h maps out every critical component of the entire program: functions, structs, and variables necessary for development. By beginning with this isntead of main.c, I can get a clearer understanding of the direction and steps needed to proceed with development without having to stop for long periods of time to figure out what comes next since I effectively have a "checklist"
    - There are a couple main reasons programmers may keep C programs in seperate files, namely: organization, scalability, and collaboration. I found that organization was the biggest proponent for this method of organization, as helpers.h can provide at a quick glance all the most important components of the larger application as a whole. By also seperating the program into different files, it makes it much easier to scale the project up in future iterations, as code is organized into smaller, easier to understand files as opposed to a singular huge file containing all necessary code. This makes it easier to build onto existing files that are quicker to interpret.

- **2.) Compare the AI’s helpers.h with the struct and the function list in your README.md.
What did the AI change, add or leave out? Which version did you keep and why**

    - When the AI proceeded with my prompt, it generated a struct for the growing array:
    ```c 
    typedef struct {
        Player *items;
        size_t count;
        size_t capacity;
    } PlayerArray;
    ```

    - This was not something I included in my original README.md and was a welcome change, as growing arrays are still a little troubling for me as a beginner programmer as I find pointers tricky, and it was a great to see a reference on how to generate one.
    - I had 11 functions in my README.md and the AI carried over all 11 exactly as written, though in hindsight I realized many of these functions were written before I better understood how I was gonna incorpoate a struct as a Player datatype containing each player's name, rating, and win/loss/draw records. Originally in the first draft, I had each match stored as a struct before transitioning to using a struct for player data instead, prompting the change.
        - For this reason, I prompted the AI to revise these functions to use the Player struct as the source of all player information: name, rating, wins, losses, and draws by prompting it as follows:
        ```
        The functions look correct, though they were written before I decided to use Player as a struct for storing all player names, ratings, and win/loss/draw records, could you evaluate the functions to all utilize Player structs to obtain name and rating data as opposed to manually inputting them as variables
        ```
        - Note that no mentioned of win/loss/draw record was included in the prompt, as these variables are incremented by user input since the user has to tell the program who won/lost/drew.

- **3.) Explain what your function does, one line or one block at a time.**

    - I actually did two functions, but mostly because they're almost identical in function. My functions are displayPlayersByName() and displayPlayersByElo(), found at the bottom of helpers.c. For this explanation i'll be using the displayPlayersByName() function as an example

    To explain line by line:

    Variables for necssary loops:
    ```c
        int i; // Outer sort loop variable
        int a; // Inner sort loop variable
    ```

    The first for loop, or the "outer" loop does a comparison for as many times as there are entries minus one, known as a "bubble sort."

    The second for loop inside the first "outer" loop is the "inner" loop, is the loop that is repeated in full for each singular iteration of the outer loop. For one iteration of the outer loop, a list of 30 players will be compared 29 times. Because both loops have iterations equal to the list count minus one, this means a full list of 30 players will see 29 x 29 comparisons, completing a full sort.

    For explanatory purposes, additional comments are added to the below code.
    ```c
        // For loop to compare a pair of two players until they're all correctly sorted in A-Z descending order
        // Strcmp returns 1 if the loop condition is true, so > 0 becomes the loop initialization condition to begin the swap
        for (i = 0; i < playerCount - 1; i++) {
            for (a = 0; a < playerCount - 1; a++) {
                if (strcmp(players[a].name, players[a+1].name) > 0) { // If the first entry has a string character earlier than the 2nd, the condition is true and the if statement executes
                    Player tempPlayer = players[a]; // 1st entry is assigned to a temp value
                    players[a] = players[a+1]; // 1st entry is overriden with the 2nd entry,
                    players[a+1] = tempPlayer; // 2nd entry is now replaced with the 1st entry
                }
            }
        }
    ```

    This if statement checks that the list has any players in it at all, and if so, will initialize a for loop. If not, a message is displayed.

    For explanatory purposes, additional comments are added to the below code.
    ```c
        //For loop to print out all the players once sorted, or display a message if none are found
        if (playerCount > 0) {
            for (i = 0; i < playerCount; i++) { // Increments for as many times as there are players, making sure not to skip any
                printf("#%d - %s - %d Elo\n", i+1, players[i].name, players[i].rating); // Prints out in the following format:
                // #1 - Joseph Sigona - 1000 Elo
                // #2 - Mike Doe - 850 Elo
                // #3 - Zach Doe - 2000 Elo
            }
        }
        else { // If player count is 0 or less than 0, this condition runs
            printf("No players found.\n");
        }
    ```

- **4.) Explain how your menu loop decides when to stop and how your switch statement chooses which function to call.**

    - The menu loop uses a switch statement and reads input from a variable `selectedOption`. `selectedOption` is assigned a value from variable `option`, which is given a value from interpreting a string to a long value using `strtol`. This is necessary because the `readLine` function only reads string input, and not integers. If `5abc` was provided for example, variable `endptr` prevents only the 5 from being read as if an integer, which in that case may cause the user to select option 5 on accident.

- **Compare the code that you wrote yourself with the functions that the AI wrote in Step 14. Which code do you understand better, and why?**

    - The function code written by the AI feels almost incomprehensible to me without sitting down and interpreting it for a long time, and in the case of some functions such as with addPlayer(), I would more than likely require the assistance of research, AI, or a mentor to be able to understand it well. Without having the experience of sitting down and writing the code and knowing the purpose of each line's existance, and having to learn what every new variable name that pops up is, it makes it extremely difficult to follow.
    - It's obvious to me that not having written the code yourself causes a severe disconnect with the developer and the integrity of their program. It's difficult to troubleshoot and find issues due to having no anecdotal experience in developing the code, which long-term may cost more time for the developer than if the code was just written by hand.