#include "helpers.h"

#include <stdio.h>
#include <string.h>

char *readLine(char *buffer, size_t size)
{
    if (fgets(buffer, (int)size, stdin) != NULL) {
        buffer[strcspn(buffer, "\r\n")] = '\0';
    }
    return buffer;
}

int main(void)
{
    // Load previously saved player records from the data file.

    // Repeat the menu until the user chooses 9 (Quit):
        // Display the menu and read the user's selection.
        // If the selection is invalid or not a number, display an error message and show the menu again.
        // Use a switch statement on the user's selection:
            // [1] View Player List (Sorted by Rating) - Call displayPlayersByElo()()
            // [2] View Player List (Sorted by Name) - Call displayPlayersByName()()
            // [3] Add New Player - Call addPlayer()
            // [4] Search Player - Call searchPlayer()
            // [5] Simulate A Match - Calls several functions:
                // getPlayerInfo() - Fetches the player info through function searchPlayer()
                    // OR prompts the user to register them if they don't already exist
                // getMatchResult() - User inputs the match result
                // calculateExpectedAdjustment() - Calculates the amount ratings are adjusted by given the provide player ratings
                // calculateNewRating() - Calculates the new ratings of the players based on the match result
                // displayPlayerInfo() - Prints the new player ratings
                // displayMatchResult() - Prints the result of the match
                    // After a match is simulated and ratings are adjusted, prompt the user to simulate another match with
                    // the same players, different players, or exit simulation.
            // [6] Save Player Data - Call savePlayers()
            // [7] Load Player Data - Call loadPlayers()
            // [9] Exit the menu loop.

    // Save all player records to the data file.
    // Free the dynamically allocated player array.
    // Terminate the program.

    return 0;
}
