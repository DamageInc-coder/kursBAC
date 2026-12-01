#include "game.h"

void generate_secret(char secret[]) {
    int digits[10] = {0};
    int count = 0;
    while (count < SECRET_LEN) {
        int num = rand() % 10;
        if (digits[num] == 0) {
            digits[num] = 1;
            secret[count] = num + '0';
            count++;
        }
    }
    secret[SECRET_LEN] = '\0';
}

void check_guess(const char secret[], const char guess[], int *bulls, int *cows) {
    *bulls = 0;
    *cows = 0;
    for (int i = 0; i < SECRET_LEN; i++) {
        if (guess[i] == secret[i]) {
            (*bulls)++;
        } else {
            for (int j = 0; j < SECRET_LEN; j++) {
                if (guess[i] == secret[j]) {
                    (*cows)++;
                    break;
                }
            }
        }
    }
}

int compare_scores(const void *a, const void *b) {
    PlayerRecord *p1 = (PlayerRecord *)a;
    PlayerRecord *p2 = (PlayerRecord *)b;
    return p2->score - p1->score;
}

void save_result(PlayerRecord new_record) {
    PlayerRecord records[MAX_PLAYERS];
    int count = 0;

    FILE *f = fopen(FILENAME, "r");
    if (f) {
        while (count < MAX_PLAYERS &&
               fscanf(f, "%49s %d %29s %d %d", records[count].name,
                      &records[count].score, records[count].result,
                      &records[count].bulls, &records[count].cows) == 5) {
            count++;
        }
        fclose(f);
    }

    if (count < MAX_PLAYERS) {
        records[count++] = new_record;
    } else {
        int worst_idx = 0;
        for (int i = 1; i < count; i++) {
            if (records[i].score < records[worst_idx].score) worst_idx = i;
        }
        if (new_record.score > records[worst_idx].score) {
            records[worst_idx] = new_record;
        }
    }

    qsort(records, count, sizeof(PlayerRecord), compare_scores);

    f = fopen(FILENAME, "w");
    if (f) {
        for (int i = 0; i < count; i++) {
            fprintf(f, "%s %d %s %d %d\n", records[i].name, records[i].score,
                    records[i].result, records[i].bulls, records[i].cows);
        }
        fclose(f);
    }
}

void show_leaderboard(void) {
    PlayerRecord r;
    Sleep(50);

    FILE *f = fopen(FILENAME, "r");

    printf("\n--- ÒÀÁËÈÖÀ ËÈÄÅÐÎÂ ---\n");
    printf("------------------------------------------\n");

    if (f) {
        while (fscanf(f, "%49s %d %29s %d %d", r.name, &r.score,
                      r.result, &r.bulls, &r.cows) == 5) {
            printf("| %-12s | %-6d | %-12s |\n", r.name, r.score, r.result);
        }
        fclose(f);
    } else {
        printf("Ïîêà íåò çàïèñåé.\n");
    }
    printf("------------------------------------------\n");
}

void clear_screen(void) {
    system("cls");
}

void print_history(Attempt history[], int count) {
    if (count == 0) return;
    printf("\n--- ÈÑÒÎÐÈß ÏÎÏÛÒÎÊ ---\n");
    printf("| ×èñëî    | Áûêè  | Êîðîâû  |\n");
    printf("------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("| %-8s | %-5d | %-7d |\n", history[i].guess, history[i].bulls, history[i].cows);
    }
    printf("------------------------------\n");
}

void wait_for_enter(const char *msg) {
    printf("%s", msg);
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    getchar();
}
