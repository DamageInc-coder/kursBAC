#include "game.h"

int is_valid_guess(const char *guess) {
    if (strlen(guess) != SECRET_LEN) return 0;
    for (int i = 0; i < SECRET_LEN; i++) {
        if (guess[i] < '0' || guess[i] > '9') return 0;
        for (int j = i + 1; j < SECRET_LEN; j++) {
            if (guess[i] == guess[j]) return 0;
        }
    }
    return 1;
}

int main(void) {
    // Устанавливаем русскую локаль
    setlocale(LC_ALL, "Russian");
    srand((unsigned int)time(NULL));

    char secret[SECRET_LEN + 1];
    char guess[20];
    char player_name[50];
    int bulls, cows;
    int attempts = 0;
    Attempt history[MAX_ATTEMPTS];

    FILE *init_f = fopen(FILENAME, "a");
    if (init_f) fclose(init_f);

    clear_screen();
    printf("==========================================\n");
    printf("   ДОБРО ПОЖАЛОВАТЬ В 'БЫКИ И КОРОВЫ'!\n");
    printf("==========================================\n");
    printf("Введите ваше имя: ");

    if (scanf("%49s", player_name) != 1) {
        strcpy(player_name, "Player");
    }
    while (getchar() != '\n');

    generate_secret(secret);

    while (attempts < MAX_ATTEMPTS) {
        clear_screen();

        printf("Игрок: %s\n\n", player_name);
        printf("Загадано 4-значное число с неповторяющимися цифрами.\n");

        print_history(history, attempts);

        printf("\nПопытка %d из %d\n", attempts + 1, MAX_ATTEMPTS);
        printf("Ваш вариант: ");

        if (!fgets(guess, sizeof(guess), stdin)) {
            break;
        }
        guess[strcspn(guess, "\n")] = '\0';

        if (!is_valid_guess(guess)) {
            printf("\n[!] Ошибка: нужно ввести 4 РАЗНЫЕ цифры (0-9).\n");
            wait_for_enter("Нажмите Enter для повтора...");
            continue;
        }

        attempts++;
        check_guess(secret, guess, &bulls, &cows);

        strcpy(history[attempts - 1].guess, guess);
        history[attempts - 1].bulls = bulls;
        history[attempts - 1].cows = cows;

        if (bulls == 4) {
            clear_screen();
            print_history(history, attempts);
            printf("\n*** ПОБЕДА! Число %s угадано за %d ходов! ***\n", secret, attempts);

            PlayerRecord rec;
            strncpy(rec.name, player_name, sizeof(rec.name) - 1);
            rec.name[sizeof(rec.name) - 1] = '\0';
            rec.score = (MAX_ATTEMPTS - attempts + 1) * 100;
            strcpy(rec.result, "Победа");
            rec.bulls = bulls;
            rec.cows = cows;
            save_result(rec);

            wait_for_enter("\nНажмите Enter для просмотра таблицы лидеров...");
            break;
        }
    }

    if (attempts >= MAX_ATTEMPTS) {
        clear_screen();
        print_history(history, attempts);
        printf("\nК сожалению, вы проиграли. Загаданное число: %s\n", secret);

        PlayerRecord rec;
        strncpy(rec.name, player_name, sizeof(rec.name) - 1);
        rec.name[sizeof(rec.name) - 1] = '\0';
        rec.score = 0;
        strcpy(rec.result, "Поражение");
        rec.bulls = 0;
        rec.cows = 0;
        save_result(rec);

        wait_for_enter("\nНажмите Enter для просмотра таблицы лидеров...");
    }

    clear_screen();
    show_leaderboard();
    printf("\nСпасибо за игру!\n");
    wait_for_enter("Нажмите Enter для выхода...");

    return 0;
}
