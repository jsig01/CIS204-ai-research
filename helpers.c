#include "helpers.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

// Non-AI written functions are the last two functions at the bottom!

#define INITIAL_PLAYER_CAPACITY 8
#define PLAYER_DATA_FILE "players.txt"

static int readInputLine(const char *prompt, char *buffer, size_t size)
{
    size_t length;
    int character;

    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        return 0;
    }

    length = strcspn(buffer, "\r\n");
    if (buffer[length] == '\0') {
        int extraCharacters = 0;

        while ((character = getchar()) != '\n' && character != EOF) {
            extraCharacters = 1;
        }
        if (extraCharacters) {
            return -1;
        }
    }

    buffer[length] = '\0';
    return 1;
}

static int namesMatch(const char *left, const char *right)
{
    while (*left != '\0' && *right != '\0') {
        if (tolower((unsigned char)*left) != tolower((unsigned char)*right)) {
            return 0;
        }
        ++left;
        ++right;
    }
    return *left == '\0' && *right == '\0';
}

static int askYesNo(const char *prompt)
{
    char input[16];

    for (;;) {
        int status = readInputLine(prompt, input, sizeof(input));
        if (status == 0) {
            return -1;
        }
        if (status < 0) {
            printf("Please answer y or n.\n");
            continue;
        }
        if (namesMatch(input, "y") || namesMatch(input, "yes")) {
            return 1;
        }
        if (namesMatch(input, "n") || namesMatch(input, "no")) {
            return 0;
        }
        printf("Please answer y or n.\n");
    }
}

static int selectPlayer(PlayerArray *players, const char *playerLabel,
                        size_t *selectedIndex, size_t excludedIndex)
{
    char name[128];

    for (;;) {
        char prompt[96];
        int status;
        size_t i;
        int found = 0;

        snprintf(prompt, sizeof(prompt),
                 "Enter %s name (or 0 to cancel): ", playerLabel);
        status = readInputLine(prompt, name, sizeof(name));
        if (status == 0) {
            return 0;
        }
        if (status < 0) {
            printf("Name is too long. Try again.\n");
            continue;
        }
        if (strcmp(name, "0") == 0) {
            return 0;
        }
        if (name[0] == '\0') {
            printf("Enter a player name.\n");
            continue;
        }

        for (i = 0; i < players->count; ++i) {
            Player *player = &players->items[i];
            char confirmPrompt[96];
            int confirmed;

            if (!namesMatch(player->name, name)) {
                continue;
            }
            found = 1;
            printf("\nName: %s\nRating: %d\nWins: %d\nLosses: %d\nDraws: %d\n",
                   player->name, player->rating, player->wins,
                   player->losses, player->draws);
            snprintf(confirmPrompt, sizeof(confirmPrompt),
                     "Is this the correct %s? (y/n): ", playerLabel);
            confirmed = askYesNo(confirmPrompt);
            if (confirmed < 0) {
                return 0;
            }
            if (!confirmed) {
                continue;
            }
            if (i == excludedIndex ||
                (excludedIndex != SIZE_MAX &&
                 namesMatch(player->name, players->items[excludedIndex].name))) {
                printf("Choose a different player for the other side of the match.\n");
                continue;
            }
            *selectedIndex = i;
            return 1;
        }

        if (found) {
            printf("No matching player was confirmed. Search again or cancel.\n");
            continue;
        }

        printf("No player named \"%s\" was found.\n", name);
        for (;;) {
            char choice[16];
            status = readInputLine(
                "1. Search again  2. Register new player  3. Cancel: ",
                choice, sizeof(choice));
            if (status == 0) {
                return 0;
            }
            if (status < 0) {
                printf("Invalid choice.\n");
                continue;
            }
            if (strcmp(choice, "1") == 0) {
                break;
            }
            if (strcmp(choice, "2") == 0) {
                Player newPlayer = registerPlayer();
                PlayerStatus addStatus;

                if (newPlayer.name[0] == '\0') {
                    return 0;
                }
                for (i = 0; i < players->count; ++i) {
                    if (namesMatch(players->items[i].name, newPlayer.name)) {
                        printf("A player with that name already exists. Search for them instead.\n");
                        break;
                    }
                }
                if (i < players->count) {
                    break;
                }

                addStatus = addPlayer(players, &newPlayer);
                if (addStatus != PLAYER_STATUS_OK) {
                    fprintf(stderr, "Could not register player (status %d).\n",
                            (int)addStatus);
                    return 0;
                }
                *selectedIndex = players->count - 1;
                return 1;
            }
            if (strcmp(choice, "3") == 0) {
                return 0;
            }
            printf("Invalid choice. Choose 1, 2, or 3.\n");
        }
    }
}

static PlayerStatus appendPlayer(PlayerArray *players, const Player *player)
{
    Player *resized;
    size_t newCapacity;
    const char *nameEnd;

    if (players == NULL || player == NULL) {
        return PLAYER_STATUS_INVALID_ARGUMENT;
    }
    if (players->count > players->capacity ||
        (players->capacity > 0 && players->items == NULL)) {
        return PLAYER_STATUS_INVALID_ARGUMENT;
    }

    nameEnd = memchr(player->name, '\0', sizeof(player->name));
    if (nameEnd == NULL || nameEnd == player->name ||
        strpbrk(player->name, "|\r\n") != NULL ||
        player->rating < 100 || player->wins < 0 ||
        player->losses < 0 || player->draws < 0) {
        return PLAYER_STATUS_INVALID_PLAYER;
    }

    if (players->count == players->capacity) {
        if (players->capacity == 0) {
            newCapacity = INITIAL_PLAYER_CAPACITY;
        } else {
            if (players->capacity > SIZE_MAX / 2) {
                return PLAYER_STATUS_OUT_OF_MEMORY;
            }
            newCapacity = players->capacity * 2;
        }
        if (newCapacity > SIZE_MAX / sizeof(*players->items)) {
            return PLAYER_STATUS_OUT_OF_MEMORY;
        }

        resized = (Player *)realloc(players->items,
                                    newCapacity * sizeof(*players->items));
        if (resized == NULL) {
            return PLAYER_STATUS_OUT_OF_MEMORY;
        }
        players->items = resized;
        players->capacity = newCapacity;
    }

    players->items[players->count++] = *player;
    return PLAYER_STATUS_OK;
}

PlayerStatus addPlayer(PlayerArray *players, const Player *player)
{
    PlayerStatus status = appendPlayer(players, player);

    if (status != PLAYER_STATUS_OK) {
        return status;
    }

    status = savePlayers(players, PLAYER_DATA_FILE);
    if (status != PLAYER_STATUS_OK) {
        fprintf(stderr,
                "Player was added for this session, but could not be saved to %s (status %d).\n",
                PLAYER_DATA_FILE, (int)status);
    }
    return PLAYER_STATUS_OK;
}

PlayerStatus loadPlayers(PlayerArray *players, const char *filename)
{
    FILE *file;
    PlayerArray loaded = {NULL, 0, 0};
    char line[256];
    PlayerStatus status;

    if (players == NULL || filename == NULL) {
        return PLAYER_STATUS_INVALID_ARGUMENT;
    }

    file = fopen(filename, "r");
    if (file == NULL) {
        return PLAYER_STATUS_IO_ERROR;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        char *fields[5];
        char *separator;
        size_t i;
        Player player;
        int values[4];

        size_t length = strlen(line);
        if (strchr(line, '\n') == NULL) {
            int next = fgetc(file);
            if (next != EOF) {
                fclose(file);
                free(loaded.items);
                return PLAYER_STATUS_INVALID_FILE;
            }
            if (ferror(file)) {
                fclose(file);
                free(loaded.items);
                return PLAYER_STATUS_IO_ERROR;
            }
        }
        if (length > 0 && line[length - 1] == '\n') {
            line[--length] = '\0';
        }
        if (length > 0 && line[length - 1] == '\r') {
            line[length - 1] = '\0';
        }

        fields[0] = line;
        for (i = 0; i < 4; ++i) {
            separator = strchr(fields[i], '|');
            if (separator == NULL) {
                fclose(file);
                free(loaded.items);
                return PLAYER_STATUS_INVALID_FILE;
            }
            *separator = '\0';
            fields[i + 1] = separator + 1;
        }
        if (strchr(fields[4], '|') != NULL ||
            strlen(fields[0]) == 0 ||
            strlen(fields[0]) >= sizeof(player.name)) {
            fclose(file);
            free(loaded.items);
            return PLAYER_STATUS_INVALID_FILE;
        }

        memset(&player, 0, sizeof(player));
        strcpy(player.name, fields[0]);
        for (i = 0; i < 4; ++i) {
            char *end;
            long parsed;

            if (*fields[i + 1] == '\0') {
                fclose(file);
                free(loaded.items);
                return PLAYER_STATUS_INVALID_FILE;
            }
            errno = 0;
            parsed = strtol(fields[i + 1], &end, 10);
            if (errno == ERANGE || end == fields[i + 1] || *end != '\0' ||
                parsed < (i == 0 ? 100 : 0) || parsed > INT_MAX) {
                fclose(file);
                free(loaded.items);
                return PLAYER_STATUS_INVALID_FILE;
            }
            values[i] = (int)parsed;
        }
        player.rating = values[0];
        player.wins = values[1];
        player.losses = values[2];
        player.draws = values[3];

        status = appendPlayer(&loaded, &player);
        if (status != PLAYER_STATUS_OK) {
            fclose(file);
            free(loaded.items);
            return status;
        }
    }

    if (ferror(file)) {
        fclose(file);
        free(loaded.items);
        return PLAYER_STATUS_IO_ERROR;
    }
    if (fclose(file) != 0) {
        free(loaded.items);
        return PLAYER_STATUS_IO_ERROR;
    }

    free(players->items);
    *players = loaded;
    return PLAYER_STATUS_OK;
}

PlayerStatus savePlayers(const PlayerArray *players, const char *filename)
{
    FILE *file;
    size_t i;
    const char *nameEnd;

    if (players == NULL || filename == NULL) {
        return PLAYER_STATUS_INVALID_ARGUMENT;
    }
    if (players->count > players->capacity ||
        (players->capacity > 0 && players->items == NULL)) {
        return PLAYER_STATUS_INVALID_ARGUMENT;
    }

    for (i = 0; i < players->count; ++i) {
        nameEnd = memchr(players->items[i].name, '\0',
                         sizeof(players->items[i].name));
        if (nameEnd == NULL || nameEnd == players->items[i].name ||
            strpbrk(players->items[i].name, "|\r\n") != NULL ||
            players->items[i].rating < 100 ||
            players->items[i].wins < 0 ||
            players->items[i].losses < 0 ||
            players->items[i].draws < 0) {
            return PLAYER_STATUS_INVALID_PLAYER;
        }
    }

    file = fopen(filename, "w");
    if (file == NULL) {
        return PLAYER_STATUS_IO_ERROR;
    }
    for (i = 0; i < players->count; ++i) {
        if (fprintf(file, "%s|%d|%d|%d|%d\n",
                    players->items[i].name, players->items[i].rating,
                    players->items[i].wins, players->items[i].losses,
                    players->items[i].draws) < 0) {
            fclose(file);
            return PLAYER_STATUS_IO_ERROR;
        }
    }
    if (fclose(file) != 0) {
        return PLAYER_STATUS_IO_ERROR;
    }
    return PLAYER_STATUS_OK;
}

int calculateNewRating(const Player *player, double gameResult, double expectedAdjustment)
{
    double calculated;

    if (player == NULL) {
        return 0;
    }
    calculated = player->rating + 32.0 *
                 (gameResult - expectedAdjustment);
    calculated = round(calculated);
    if (calculated > INT_MAX) {
        return INT_MAX;
    }
    if (calculated < INT_MIN) {
        return INT_MIN;
    }
    return (int)calculated;
}

double calculateExpectedAdjustment(const Player *currentPlayer, const Player *opponentPlayer)
{
    double exponent;

    if (currentPlayer == NULL || opponentPlayer == NULL) {
        return 0.0;
    }
    exponent = (double)(opponentPlayer->rating - currentPlayer->rating) / 400.0;
    return 1.0 / (1.0 + pow(10.0, exponent));
}

void getPlayerInfo(Player *player1, Player *player2)
{
    // Pointers to the Player structs from the player array
    Player *players[2] = {player1, player2};
    char input[128];
    size_t i;

    // Function terminates if NULL is detected for a nonexistant player name
        if (player1 == NULL || player2 == NULL) {
            return;
        }

    // For loop to initialize the player's name(s)
    for (i = 0; i < 2; ++i) {
        char prompt[64];

        snprintf(prompt, sizeof(prompt), "Enter player %zu name: ", i + 1);
        for (;;) {
            int status = readInputLine(prompt, input, sizeof(input));

            if (status == 0) {
                return;
            }
            if (status < 0 || input[0] == '\0' ||
                strlen(input) >= sizeof(players[i]->name) ||
                strpbrk(input, "|\r\n") != NULL) {
                printf("Enter a name of 1 to 63 characters without | characters.\n");
                continue;
            }
            memcpy(players[i]->name, input, strlen(input) + 1);
            break;
        }

        // For loop to initialize the player's elo rating(s)
        snprintf(prompt, sizeof(prompt), "Enter player %zu Elo rating: ", i + 1);
        for (;;) {
            char *end;
            long rating;
            int status = readInputLine(prompt, input, sizeof(input));

            if (status == 0) {
                return;
            }
            if (status < 0) {
                printf("Enter an elo rating of at least 100.\n");
                continue;
            }
            errno = 0;
            rating = strtol(input, &end, 10);
            if (errno == ERANGE || end == input || *end != '\0' ||
                rating < 100 || rating > INT_MAX) {
                printf("Enter an elo rating of at least 100.\n");
                continue;
            }
            players[i]->rating = (int)rating;
            break;
        }
    }
}

double getMatchResult(double matchResult)
{
    char input[32];
    (void)matchResult;

    do {
        int status = readInputLine(
            "Enter match result for player 1 (win, draw, or loss): ",
            input, sizeof(input));
        if (status == 0) {
            return -1.0;
        }
        if (status < 0) {
            printf("Enter a shorter result.\n");
            continue;
        }
        for (char *p = input; *p != '\0'; ++p) {
            if (*p >= 'A' && *p <= 'Z') {
                *p = (char)(*p - 'A' + 'a');
            }
        }
        if (strcmp(input, "win") == 0 || strcmp(input, "1") == 0) {
            return 1.0;
        }
        if (strcmp(input, "draw") == 0 || strcmp(input, "0.5") == 0) {
            return 0.5;
        }
        if (strcmp(input, "loss") == 0 || strcmp(input, "0") == 0) {
            return 0.0;
        }
    } while (1);
}

void displayPlayerInfo(const Player *oldPlayer, const Player *newPlayer)
{
    int adjustment;

    if (oldPlayer == NULL || newPlayer == NULL) {
        return;
    }
    adjustment = newPlayer->rating - oldPlayer->rating;
    printf("%s: previous rating %d, new rating %d, adjustment %+d\n",
           oldPlayer->name, oldPlayer->rating, newPlayer->rating, adjustment);
}

void displayMatchResult(double gameResult, const Player *player)
{
    if (player == NULL) {
        return;
    }
    if (gameResult == 1.0) {
        printf("%s won the match.\n", player->name);
    } else if (gameResult == 0.5) {
        printf("%s drew the match.\n", player->name);
    } else {
        printf("%s lost the match.\n", player->name);
    }
}

void searchPlayer(PlayerArray *players)
{
    char searchName[128];

    if (players == NULL || (players->count > 0 && players->items == NULL)) {
        fprintf(stderr, "Cannot search: invalid player list.\n");
        return;
    }
    if (players->count == 0) {
        printf("No players found.\n");
        return;
    }

    for (;;) {
        size_t i;
        size_t matches = 0;
        int status;
        int repeat;

        status = readInputLine(
            "\nEnter a player name to search (or 0 to exit): ",
            searchName, sizeof(searchName));
        if (status == 0 || (status > 0 && strcmp(searchName, "0") == 0)) {
            return;
        }
        if (status < 0) {
            printf("Name is too long. Try again.\n");
            continue;
        }
        if (searchName[0] == '\0') {
            printf("Enter a non-empty name.\n");
            continue;
        }

        for (i = 0; i < players->count; ++i) {
            if (namesMatch(players->items[i].name, searchName)) {
                const Player *player = &players->items[i];
                printf("%s | Rating: %d | Wins: %d | Losses: %d | Draws: %d\n",
                       player->name, player->rating, player->wins,
                       player->losses, player->draws);
                ++matches;
            }
        }
        if (matches == 0) {
            printf("No player named \"%s\" was found.\n", searchName);
        }

        repeat = askYesNo("Search for another player? (y/n): ");
        if (repeat <= 0) {
            return;
        }
    }
}

Player registerPlayer(void)
{
    Player player = {0};
    char input[128];
    char *end;

    for (;;) {
        long rating;
        int status;

        status = readInputLine("Enter the player's name: ", input, sizeof(input));
        if (status == 0) {
            return player;
        }
        if (status < 0 || input[0] == '\0' ||
            strlen(input) >= sizeof(player.name) ||
            strpbrk(input, "|\r\n") != NULL) {
            printf("Enter a name of 1 to 63 characters without | characters.\n");
            continue;
        }
        strcpy(player.name, input);

        status = readInputLine("Enter the player's Elo rating (minimum 100): ",
                               input, sizeof(input));
        if (status == 0) {
            player.name[0] = '\0';
            return player;
        }
        if (status < 0) {
            printf("Enter a valid integer rating.\n");
            continue;
        }
        errno = 0;
        rating = strtol(input, &end, 10);
        if (errno == ERANGE || end == input || *end != '\0' ||
            rating < 100 || rating > INT_MAX) {
            printf("Enter a whole-number rating of at least 100.\n");
            player.name[0] = '\0';
            continue;
        }
        player.rating = (int)rating;
        return player;
    }
}

void simulateMatch(PlayerArray *players)
{
    size_t player1Index = 0;
    size_t player2Index = 0;
    int reusePlayers = 0;

    if (players == NULL || players->count > players->capacity ||
        (players->count > 0 && players->items == NULL)) {
        fprintf(stderr, "Cannot simulate a match: invalid player list.\n");
        return;
    }

    for (;;) {
        Player oldPlayer1;
        Player oldPlayer2;
        Player newPlayer1;
        Player newPlayer2;
        double result;
        double expected1;
        double expected2;
        char choice[16];
        int status;

        if (!reusePlayers) {
            if (!selectPlayer(players, "Player 1", &player1Index, SIZE_MAX)) {
                return;
            }
            if (!selectPlayer(players, "Player 2", &player2Index, player1Index)) {
                return;
            }
        }

        oldPlayer1 = players->items[player1Index];
        oldPlayer2 = players->items[player2Index];
        result = getMatchResult(0.0);
        if (result < 0.0) {
            return;
        }

        expected1 = calculateExpectedAdjustment(&oldPlayer1, &oldPlayer2);
        expected2 = calculateExpectedAdjustment(&oldPlayer2, &oldPlayer1);
        newPlayer1 = oldPlayer1;
        newPlayer2 = oldPlayer2;
        newPlayer1.rating = calculateNewRating(&oldPlayer1, result, expected1);
        newPlayer2.rating = calculateNewRating(&oldPlayer2, 1.0 - result,
                                               expected2);

        if (result == 1.0) {
            if (newPlayer1.wins == INT_MAX || newPlayer2.losses == INT_MAX) {
                fprintf(stderr, "Cannot record this match: a record counter is full.\n");
                return;
            }
            ++newPlayer1.wins;
            ++newPlayer2.losses;
        } else if (result == 0.0) {
            if (newPlayer1.losses == INT_MAX || newPlayer2.wins == INT_MAX) {
                fprintf(stderr, "Cannot record this match: a record counter is full.\n");
                return;
            }
            ++newPlayer1.losses;
            ++newPlayer2.wins;
        } else {
            if (newPlayer1.draws == INT_MAX || newPlayer2.draws == INT_MAX) {
                fprintf(stderr, "Cannot record this match: a record counter is full.\n");
                return;
            }
            ++newPlayer1.draws;
            ++newPlayer2.draws;
        }

        players->items[player1Index] = newPlayer1;
        players->items[player2Index] = newPlayer2;

        status = savePlayers(players, PLAYER_DATA_FILE);
        if (status != PLAYER_STATUS_OK) {
            fprintf(stderr,
                    "Match results were recorded for this session, but could not be saved to %s (status %d).\n",
                    PLAYER_DATA_FILE, (int)status);
        }

        displayMatchResult(result, &newPlayer1);
        displayMatchResult(1.0 - result, &newPlayer2);
        displayPlayerInfo(&oldPlayer1, &newPlayer1);
        displayPlayerInfo(&oldPlayer2, &newPlayer2);

        for (;;) {
            status = readInputLine(
                "\n1. Simulate again with the same players\n"
                "2. Simulate with different players\n"
                "3. Return to the main menu\n"
                "Choose an option: ",
                choice, sizeof(choice));
            if (status == 0 || (status > 0 && strcmp(choice, "3") == 0)) {
                return;
            }
            if (status > 0 && strcmp(choice, "1") == 0) {
                reusePlayers = 1;
                break;
            }
            if (status > 0 && strcmp(choice, "2") == 0) {
                reusePlayers = 0;
                break;
            }
            printf("Invalid choice. Choose 1, 2, or 3.\n");
        }
    }
}

// WRITTEN WITHOUT AI
void displayPlayersByElo(Player players[], int playerCount)
{
    int i; // Outer sort loop variable
    int a; // Inner sort loop variable

    // For loop to compare a pair of two players until they're all correctly sorted in descending order
    for (i = 0; i < playerCount; i++) {
        for (a = 0; a < playerCount - 1; a++) {
            if (players[a].rating < players[a+1].rating) {
                Player tempPlayer = players[a];
                players[a] = players[a+1];
                players[a+1] = tempPlayer;
            }
        }
    }

    //For loop to print out all the players once sorted, or display a message if none are found
    if (playerCount > 0) {
        for (i = 0; i < playerCount; i++) {
            printf("#%d - %s - %d Elo\n", i+1, players[i].name, players[i].rating);
        }
    }
    else {
        printf("No players found.\n");
    }
}

// WRITTEN WITHOUT AI
void displayPlayersByName(Player players[], int playerCount)
{
    int i; // Outer sort loop variable
    int a; // Inner sort loop variable

    // For loop to compare a pair of two players until they're all correctly sorted in A-Z descending order
    // Strcmp returns 1 if the loop condition is true, so > 0 becomes the loop initialization condition to begin the swap
    for (i = 0; i < playerCount - 1; i++) {
        for (a = 0; a < playerCount - 1; a++) {
            if (strcmp(players[a].name, players[a+1].name) > 0) {
                Player tempPlayer = players[a];
                players[a] = players[a+1];
                players[a+1] = tempPlayer;
            }
        }
    }

    //For loop to print out all the players once sorted, or display a message if none are found
    if (playerCount > 0) {
        for (i = 0; i < playerCount; i++) {
            printf("#%d - %s - %d Elo\n", i+1, players[i].name, players[i].rating);
        }
    }
    else {
        printf("No players found.\n");
    }
}