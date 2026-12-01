#ifndef GAME_H
#define GAME_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>
#include <windows.h>

#define SECRET_LEN 4
#define MAX_PLAYERS 100
#define MAX_ATTEMPTS 10
#define FILENAME "leaders.txt"

typedef struct {
    char name[50];
    int score;
    char result[30];
    int bulls;
    int cows;
} PlayerRecord;

typedef struct {
    char guess[10];
    int bulls;
    int cows;
} Attempt;

void generate_secret(char secret[]);
void check_guess(const char secret[], const char guess[], int *bulls, int *cows);
void save_result(PlayerRecord new_record);
void show_leaderboard(void);
void clear_screen(void);
void print_history(Attempt history[], int count);
void wait_for_enter(const char *msg);

#endif // GAME_H
