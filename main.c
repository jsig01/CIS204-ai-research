#include "helpers.h"
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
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

    // Initialization loop for when the program is launched

    // Menu variables
    int selectedOption = 0;
    double versionNumber = 1.0;
    char input[16];
    char *endptr;

    // Array for storing player records
    PlayerArray playerArray = {NULL, 0, 0};

    #define PLAYER_DATA_FILE "players.txt"

    // Loads players from players.txt data file by default, defined by
    errno = 0;
    PlayerStatus loadStatus = loadPlayers(&playerArray, PLAYER_DATA_FILE);
    if (loadStatus != PLAYER_STATUS_OK &&
        !(loadStatus == PLAYER_STATUS_IO_ERROR && errno == ENOENT)) {
        fprintf(stderr, "Could not load player data from %s (status %d).\n",
                PLAYER_DATA_FILE, (int)loadStatus);
        free(playerArray.items);
        return EXIT_FAILURE;
    }

    // WRITTEN WITHOUT AI
    while (selectedOption != 9 ) {

        printf("Welcome to Chess Elo Simulator V%.1f by Joseph Sigona!\n", versionNumber);
        printf("To begin, select an operation and type the number corresponding to the intended action below:\n");
        printf("[1] - View Player List (Sorted by Rating)\n");
        printf("[2] - View Player List (Sorted by Name)\n");
        printf("[3] - Add New Player\n");
        printf("[4] - Search Player\n");
        printf("[5] - Simulate A Match\n");
        printf("[6] - Save Player Data\n");
        printf("[7] - Load Player Data\n");
        printf("[9] - Exit\n");

        // If input cannot be interpreted or it reaches EOF, defaults to option 9 and terminates
        if (readLine(input, sizeof(input)) == NULL || feof(stdin)) {
            selectedOption = 9;
            break;
        }

        // Variable for converting readLine's string input into a long data value
        long option = strtol(input, &endptr, 10);

        if (endptr == input || *endptr != '\0' || option < 1 || option > 9) {
            printf("Invalid selection! Please enter a valid number.\n");
            continue;
        }

        // Interprets variable option's long data to be read into switch statement
        selectedOption = (int)option;
        switch (selectedOption) {
            case 1: // View Player List (Sorted by Rating)
                displayPlayersByElo(playerArray.items, (int)playerArray.count);
                break;
            case 2: // View Player List (Sorted by Name)
                displayPlayersByName(playerArray.items, (int)playerArray.count);
                break;
            case 3: { // Add New Player
                Player newPlayer = registerPlayer();

                // Validation to print an error if a player cannot be registered
                PlayerStatus status = addPlayer(&playerArray, &newPlayer);
                if (status != PLAYER_STATUS_OK) {
                    printf("Could not add player due to status: %d.\n", (int)status);
                }
                else {
                    printf("Player %s registered!\n", newPlayer.name);
                }
                break;
            }
            case 4: // Search Player
                searchPlayer(&playerArray);
                break;
            case 5: // Simulate A Match
                simulateMatch(&playerArray);
                break;
            case 6: { // Save Player Data
                char fileName[128];
                printf("Enter the filename to save player data to: ");
                if (readLine(fileName, sizeof(fileName)) == NULL || feof(stdin)) {
                    printf("Could not read the filename.\n");
                    break;
                }

                PlayerStatus status = savePlayers(&playerArray, fileName);
                if (status != PLAYER_STATUS_OK) {
                    printf("Could not save player data (status %d).\n", (int)status);
                } else {
                    printf("Player data saved to %s.\n", fileName);
                }
                break;
            }
            case 7: { // Load Player Data
                char fileName[128];
                printf("Enter the filename to load player data from: ");
                if (readLine(fileName, sizeof(fileName)) == NULL || feof(stdin)) {
                    printf("Could not read the filename.\n");
                    break;
                }

                PlayerStatus status = loadPlayers(&playerArray, fileName);
                if (status != PLAYER_STATUS_OK) {
                    printf("Could not load player data (status %d).\n", (int)status);
                } else {
                    printf("Player data loaded from %s.\n", fileName);
                }
                break;
            }
            case 9: // Exit
                printf("Thank you for using Chess Elo Simulator!\n");
                break;
            default: // Fallback in case an invalid input is provided and not caught by the if statement for endptr
                printf("Invalid selection! Please enter a valid number.\n");
                break;
        }
    }

    free(playerArray.items);
    return 0;
}
