#ifndef HELPERS_H
#define HELPERS_H

#include <stddef.h>

typedef struct {
    char name[64];
    int rating;
    int wins;
    int losses;
    int draws;
} Player;

typedef struct {
    Player *items;
    size_t count;
    size_t capacity;
} PlayerArray;

typedef enum {
    PLAYER_STATUS_OK,
    PLAYER_STATUS_INVALID_ARGUMENT,
    PLAYER_STATUS_INVALID_PLAYER,
    PLAYER_STATUS_OUT_OF_MEMORY,
    PLAYER_STATUS_IO_ERROR,
    PLAYER_STATUS_INVALID_FILE
} PlayerStatus;

PlayerStatus addPlayer(PlayerArray *players, const Player *player); // Adds a player to the overall player list/array
PlayerStatus loadPlayers(PlayerArray *players, const char *filename); // Loads player list from a file
PlayerStatus savePlayers(const PlayerArray *players, const char *filename); // Saves player list to a file
int calculateNewRating(const Player *player, double gameResult, double expectedAdjustment); // Outputs a player's new rating based on match result and opponent rating
double calculateExpectedAdjustment(const Player *currentPlayer, const Player *opponentPlayer); // Calculates the amount a player's rating is adjusted based on match result and opponent rating 
void getPlayerInfo(Player *player1, Player *player2); // Fetches player information
double getMatchResult(double matchResult); // Fetches result of a match
void displayPlayerInfo(const Player *oldPlayer, const Player *newPlayer); // Outputs player information
void displayMatchResult(double gameResult, const Player *player); // Outputs match result
void displayPlayersByElo(Player players[], int playerCount); // Displays all players, sorted by elo rating
void displayPlayersByName(Player players[], int playerCount); // Displays all players, sorted by name
void searchPlayer(PlayerArray *players); // Allows the user to search for a player
Player registerPlayer(void); // Provides prompts for the user to register a new player
void simulateMatch(PlayerArray *players); // Selects players, simulates a match, and updates their records

#endif