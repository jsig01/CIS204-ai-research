#include "helpers.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_PLAYER_CAPACITY 8

PlayerStatus addPlayer(PlayerArray *players, const Player *player)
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
            fclose(file);
            free(loaded.items);
            if (next != EOF || ferror(file)) {
                return PLAYER_STATUS_IO_ERROR;
            }
            return PLAYER_STATUS_INVALID_FILE;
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

        status = addPlayer(&loaded, &player);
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
    if (calculated >= 0.0) {
        return (int)(calculated + 0.5);
    }
    return (int)(calculated - 0.5);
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
    char input[128];
    int rating;

    if (player1 == NULL || player2 == NULL) {
        return;
    }

    do {
        printf("Enter player 1 name: ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            input[0] = '\0';
        }
        input[strcspn(input, "\r\n")] = '\0';
    } while (input[0] == '\0' || strpbrk(input, "|\r\n") != NULL);
    strncpy(player1->name, input, sizeof(player1->name) - 1);
    player1->name[sizeof(player1->name) - 1] = '\0';

    do {
        printf("Enter player 1 Elo rating: ");
    } while (scanf("%d", &rating) != 1 || rating < 100);
    while (getchar() != '\n') {
    }
    player1->rating = rating;

    do {
        printf("Enter player 2 name: ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            input[0] = '\0';
        }
        input[strcspn(input, "\r\n")] = '\0';
    } while (input[0] == '\0' || strpbrk(input, "|\r\n") != NULL);
    strncpy(player2->name, input, sizeof(player2->name) - 1);
    player2->name[sizeof(player2->name) - 1] = '\0';

    do {
        printf("Enter player 2 Elo rating: ");
    } while (scanf("%d", &rating) != 1 || rating < 100);
    while (getchar() != '\n') {
    }
    player2->rating = rating;
}

double getMatchResult(double matchResult)
{
    char input[32];
    (void)matchResult;

    do {
        printf("Enter match result (win, draw, or loss): ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            input[0] = '\0';
        }
        input[strcspn(input, "\r\n")] = '\0';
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

void displayPlayersByElo(Player players[], int playerCount)
{
    int i; // Outer sort loop variable
    int a; // Inner sort loop variable

    // For loop to compare a pair of two players until they're all correctly sorted in descending order
    for (i = 0; i < playerCount - 1; i++) {
        for (a = 0; a < playerCount - 1; a++) {
            if (players[a].rating < players[a+1].rating) {
                Player tempPlayer = players[a];
                players[a] = players[a+1];
                players[a+1] = tempPlayer;
            }
        }
    }
}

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
}

void searchPlayer(PlayerArray *players)
{
    char choice[32];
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
        printf("\nPlayer search\n");
        printf("1. Search by name\n");
        printf("2. List all players\n");
        printf("3. Return\n");
        printf("Choose an option: ");

        if (fgets(choice, sizeof(choice), stdin) == NULL) {
            return;
        }
        choice[strcspn(choice, "\r\n")] = '\0';

        if (strcmp(choice, "1") == 0) {
            size_t i;
            size_t matches = 0;

            printf("Enter player name: ");
            if (fgets(searchName, sizeof(searchName), stdin) == NULL) {
                return;
            }
            searchName[strcspn(searchName, "\r\n")] = '\0';
            if (searchName[0] == '\0') {
                printf("Enter a non-empty name.\n");
                continue;
            }

            for (i = 0; i < players->count; ++i) {
                const unsigned char *left =
                    (const unsigned char *)players->items[i].name;
                const unsigned char *right =
                    (const unsigned char *)searchName;

                while (*left != '\0' && *right != '\0' &&
                       tolower(*left) == tolower(*right)) {
                    ++left;
                    ++right;
                }
                if (*left == '\0' && *right == '\0') {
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
        } else if (strcmp(choice, "2") == 0) {
            size_t i;

            for (i = 0; i < players->count; ++i) {
                const Player *player = &players->items[i];
                printf("%s | Rating: %d | Wins: %d | Losses: %d | Draws: %d\n",
                       player->name, player->rating, player->wins,
                       player->losses, player->draws);
            }
        } else if (strcmp(choice, "3") == 0) {
            return;
        } else {
            printf("Invalid option. Choose 1, 2, or 3.\n");
        }
    }
}
