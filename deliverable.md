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

- **5.) Compare the code that you wrote yourself with the functions that the AI wrote in Step 14. Which code do you understand better, and why?**

    - The function code written by the AI feels almost incomprehensible to me without sitting down and interpreting it for a long time, and in the case of some functions such as with addPlayer(), I would more than likely require the assistance of research, AI, or a mentor to be able to understand it well. Without having the experience of sitting down and writing the code and knowing the purpose of each line's existance, and having to learn what every new variable name that pops up is, it makes it extremely difficult to follow.
    - It's obvious to me that not having written the code yourself causes a severe disconnect with the developer and the integrity of their program. It's difficult to troubleshoot and find issues due to having no anecdotal experience in developing the code, which long-term may cost more time for the developer than if the code was just written by hand.

- **6.) Did your code compile without any errors or warnings the first time you compiled it?**

    - Unfortunately mine had what I think is 2 warnings and an error, i'm unsure of what to make of the first 4 lines, but the last line does output an error. I suspected the first 4 lines to be reported 2 warnings.

- **7.) If not, please copy and paste the errors and warnings here.**
```
/usr/bin/ld: helpers.o: in function `calculateNewRating':
helpers.c:(.text+0x12ad): undefined reference to `round'
/usr/bin/ld: helpers.o: in function `calculateExpectedAdjustment':
helpers.c:(.text+0x1358): undefined reference to `pow'
collect2: error: ld returned 1 exit status
```

- **8.) What are main.o and helpers.o? Why can you not run main.o by itself? What job does the second gcc command do?**

    - main.o and helpers.o are the compiled machine code from attempting to compile their respective files. They have to be compiled seperately and not just main.o in itself because main.c simply doesn't contain all the code required to run the program, it's split into multiple files. main.c calls upon several functions nearly all from helpers.c but one, making it a critical dependancy for the application.
    - The second gcc command is responsible for connecting the two applications together, effectively making the computer understand that the two programs are necessary for each other's operation. It then combines their code into a single executable that can be ran as one without having to have multiple files.

- **9.) Choose one error or warning that you saw and explain in your own words what caused it and what changed in the code to fix it. I**

    - Something I neglected to realize as one pointed out in feedback from Part 1 of the overall project, is that -lm is needed to be added at the end of the link command compilation. This is due to the inplementation of the math library being seperate from the program by default. The computer has be told to connect the math library to the application in order for it to compile with it correctly.

- **10.) Which of your six test cases failed the first time, if any? Explain the logical error that caused one failure and explain the solution.**

    - Fortunately all my test cases passed without error except case #6 where the data wasn't saved on close, effectively meaning there was no "autosave/autoload" When asking the AI, it recognized that there were issues in one function from helpers.c that were not off-limits to the AI: addPlayer(), which it promptly corrected and added the ability to save any new changes in player data automatically to players.txt.

- **11.) What number did echo $? print? Which program receives that number, and why is that number useful?**

    - The number returned from echo printed 0, which generally indicates no error in the excutive of the program. If anything other than 0, which is the return value at the end of the main.c script, is return, then there is some kind of issue preventing the script from reaching the end. Failure to return 0 means that at some point before then the script could not be continued and/or crashed, useful for programmers to identify if the program was completed.

- **12.) Add up the bytes of each member of your struct by hand. Does your total equal the size that sizeof printed? If the two numbers are different, explain what fills the gap.**

    - My Player struct contains 80 bytes for each record: 64 bytes for the name, and 4 int values equaling 16 bytes for a total of 80. This is consistent with my README.md findings and the output of sizeof.

- **13.) Use the real size of one record to calculate the bytes needed to hold 10 records and 1,000 records. Show your arithmetic. How close was the estimate that you made in Part 1, and what explains the difference?**

    - As documented in my README.md, 10 records would require a total size of 80 x 10 bytes, which is 800 bytes, or about 0.8 KB. 1000 records requires a total size of 80 x 1000 bytes, which is 80000 bytes, or about 80 KB. This is consistent with my f indings in part 1.

- **14.) Compare the address of the local variable with the address of record 0. Which one is on the stack and which one is on the heap? Why does each one live where it does?**

    - Address of a local variable: 0x7fff28b571b4
        - This is veriable selectedOption, which is automatically stored on a stack since it's declared inside main.c. It lives on the stack because the memory is automatically allocated when it is ran and executed.
    - Address of record 0: 0x564f90186490
        - This is playerArray.items[0] stored on the heap since it consists of data dynamically allocated on the memory of the system. The memory is reserved from the addPlayer() function which uses realloc(). This is on the heap because it's explicitly reserved as memory on runtime until designated to be release from free().

- **15.) How many records does your search or sort function have to look at when the list holds 10 records? How many records when the list holds 1,000 records? Would your approach still be acceptable with 100,000 records? If not, what would you change?**

    - For one example from my program, the sort functions I have require a nested loop known as a bubble sort, which require at most the amount of players in the list minus one, times that value again to fully sort. So for a list of 10 records, it completes 9 x 9 sorts since that's the list of 10 minus 1, which is 81 sorts. For a list of 1000, 999 x 999 sorts would equal to 998001 sorts. At 100,000 records, it would require 9,998,000,001, which is likely not acceptable for most reasonable computer applications and would require another method of sorting, most likely heap sorting.

- **Technical Decisions:**

    - The change I elected to make was in helpers.c to my getPlayerInfo() function. It lacked a way for validating player names, so I added a simple block of code to verify that the player name wasn't NULL:
    ```c
    // Function terminates if NULL is detected for a nonexistant player name
        if (player1 == NULL || player2 == NULL) {
            return;
        }
    ```

- **16.) Final Reflection Question 1: How did your ability (or inability) to interpret the AI’s generated code influence your confidence in the final system? Based on your experience, why is it essential for developers to understand not just what AI generates, but how and why it works?**

    - My inability to originally interpret much of the AI's code without analyzing it for a prolonged period of time didn't leave me with a lot of confidence it would work as intended. I was fortunate my program worked almost exactly how I originally intended, but it's not something that came without unease. It worried me when compiling the first couple times that anything would work as intended.
    - I believe it's essential for developer to understand what AI generates and how and why it works because in the modern day and age, security is rapidly becoming of the most vulnerable vectors of attack in computer software and applications, and C is no exception to having vulnerabilities. In addition to security, it can be extremely time-consuming trying to piece together exactly what AI-generated code is doing and following along, which can cost lots of time that a prompter may have originally thought they were saving.

- **17.) Final Reflection Question 2: Compare the code that you wrote without AI with the functions that the AI wrote. What did writing that code yourself teach you about the knowledge that a developer needs before that developer can supervise AI-generated code?**

    - The code I wrote felt structured, organized, and very readable to me. I've developed a style of writing code that feels comfortable to me, so it's easy for me to recognize even at a quick glance exactly what is happening and what may need to be modified. Compared to the AI code, the structure and organization of it was very unfamiliar to me, which costed me lots of time trying to interpret and understand it. By writing code by myself, I realized that AI can be unpredicable and imperfect, and having supervision for AI-generated code is critical for ensuring the purpose, safety, and stability of software generated with it.

1. How clearly were the project instructions and expectations explained?
9

2. How much did this project help you understand functions, structs and pointers?
9

3. How effectively did AI support your learning without replacing your own reasoning?
7

4. How appropriate was the difficulty level for your skill level?
7

5. How helpful was the structured workflow (spec → header → helpers → main)?
9

6. How confident are you in your ability to understand and explain your final program?
8

7. How useful was the debugging process for improving your skills?
7

8. How well did this project encourage your own thinking with AI assistance?
5

9. How enjoyable was the overall experience of designing and building this project?
8

10. How valuable was this project for your development as a programmer?
9