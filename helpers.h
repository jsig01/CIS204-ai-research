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

PlayerStatus addPlayer(PlayerArray *players, const Player *player);
PlayerStatus loadPlayers(PlayerArray *players, const char *filename);
PlayerStatus savePlayers(const PlayerArray *players, const char *filename);
int calculateNewRating(const Player *player, double gameResult, double expectedAdjustment);
double calculateExpectedAdjustment(const Player *currentPlayer, const Player *opponentPlayer);
void getPlayerInfo(Player *player1, Player *player2);
double getMatchResult(double matchResult);
void displayPlayerInfo(const Player *oldPlayer, const Player *newPlayer);
void displayMatchResult(double gameResult, const Player *player);
void displayPlayersByElo(Player players[], int playerCount);
void displayPlayersByName(Player players[], int playerCount);

#endif