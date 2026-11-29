#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Difficulty settings structure */
typedef struct {
    int max_number;
    int max_attempts;
    int base_points;
    const char *label;
} DifficultyConfig;

/* Function prototypes */
void clear_input_buffer(void);
int get_valid_int_in_range(const char *prompt, int min_val, int max_val);
void show_main_menu(void);
void show_instructions(void);
DifficultyConfig get_difficulty_config(int choice);
int generate_secret_number(int min_val, int max_val);
int calculate_score(DifficultyConfig config, int attempts_used, int won);
void play_round(void);

int main(void) {
    int running = 1;

    /* Seed the random number generator once at program start */
    srand((unsigned int)time(NULL));

    printf("========================================\n");
    printf("        WELCOME TO NUMBER QUEST         \n");
    printf("========================================\n");

    while (running) {
        int choice;
        show_main_menu();
        choice = get_valid_int_in_range("Enter your choice (1-3): ", 1, 3);

        switch (choice) {
            case 1:
                play_round();
                break;
            case 2:
                show_instructions();
                break;
            case 3:
                printf("\nThank you for playing Number Quest! Goodbye.\n");
                running = 0;
                break;
            default:
                printf("Invalid selection. Please try again.\n");
                break;
        }
    }

    return 0;
}

/* Clears leftover characters from standard input after scanf */
void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Discard extra characters */
    }
}

/* Prompts until the user enters a valid integer within [min_val, max_val] */
int get_valid_int_in_range(const char *prompt, int min_val, int max_val) {
    int value = 0;
    int valid = 0;

    while (!valid) {
        printf("%s", prompt);
        if (scanf("%d", &value) != 1) {
            printf("Invalid input! Please enter a valid number.\n");
            clear_input_buffer();
        } else {
            clear_input_buffer();
            if (value < min_val || value > max_val) {
                printf("Out of range! Please enter a number between %d and %d.\n",
                       min_val, max_val);
            } else {
                valid = 1;
            }
        }
    }

    return value;
}

/* Displays the main menu options */
void show_main_menu(void) {
    printf("\n--- MAIN MENU ---\n");
    printf("1. Start New Game\n");
    printf("2. How to Play\n");
    printf("3. Exit\n");
}

/* Displays game rules and scoring details */
void show_instructions(void) {
    printf("\n--- HOW TO PLAY NUMBER QUEST ---\n");
    printf("1. Choose a difficulty level:\n");
    printf("   - Easy   : Secret number from 1 to 20  (7 attempts)\n");
    printf("   - Medium : Secret number from 1 to 50  (7 attempts)\n");
    printf("   - Hard   : Secret number from 1 to 100 (8 attempts)\n");
    printf("2. Enter your guess each turn.\n");
    printf("3. After each guess, you will get a 'Too High' or 'Too Low' hint.\n");
    printf("4. Find the secret number before running out of attempts to win!\n");
    printf("5. Winning awards points based on difficulty and remaining attempts.\n");
}

/* Returns range, attempt limit, and point values based on difficulty selection */
DifficultyConfig get_difficulty_config(int choice) {
    DifficultyConfig config;

    switch (choice) {
        case 1:
            config.max_number = 20;
            config.max_attempts = 7;
            config.base_points = 100;
            config.label = "Easy";
            break;
        case 2:
            config.max_number = 50;
            config.max_attempts = 7;
            config.base_points = 200;
            config.label = "Medium";
            break;
        case 3:
        default:
            config.max_number = 100;
            config.max_attempts = 8;
            config.base_points = 350;
            config.label = "Hard";
            break;
    }

    return config;
}

/* Generates a uniform random integer within [min_val, max_val] */
int generate_secret_number(int min_val, int max_val) {
    int span = max_val - min_val + 1;
    return min_val + (rand() % span);
}

/* Computes final score for the round */
int calculate_score(DifficultyConfig config, int attempts_used, int won) {
    int remaining_attempts;

    if (!won) {
        return 0;
    }

    remaining_attempts = config.max_attempts - attempts_used;
    if (remaining_attempts < 0) {
        remaining_attempts = 0;
    }

    return config.base_points + (remaining_attempts * 25);
}

/* Runs one full round of Number Quest with replay option */
void play_round(void) {
    int play_again = 1;

    while (play_again) {
        int diff_choice;
        DifficultyConfig config;
        int secret_number;
        int attempts_used = 0;
        int won = 0;
        int score;

        printf("\n--- SELECT DIFFICULTY ---\n");
        printf("1. Easy   (1 - 20,  7 attempts)\n");
        printf("2. Medium (1 - 50,  7 attempts)\n");
        printf("3. Hard   (1 - 100, 8 attempts)\n");

        diff_choice = get_valid_int_in_range("Choose difficulty (1-3): ", 1, 3);
        config = get_difficulty_config(diff_choice);
        secret_number = generate_secret_number(1, config.max_number);

        printf("\nStarting %s mode! Guess the secret number between 1 and %d.\n",
               config.label, config.max_number);
        printf("You have %d attempts.\n", config.max_attempts);

        for (int attempt = 1; attempt <= config.max_attempts; attempt++) {
            int remaining_before = config.max_attempts - attempt + 1;
            int guess;
            char prompt[128];

            snprintf(prompt, sizeof(prompt),
                     "\nAttempt %d/%d (%d left) - Enter guess (1-%d): ",
                     attempt, config.max_attempts, remaining_before, config.max_number);

            guess = get_valid_int_in_range(prompt, 1, config.max_number);
            attempts_used = attempt;

            if (guess == secret_number) {
                won = 1;
                printf("Correct! You found the secret number %d in %d attempt(s)!\n",
                       secret_number, attempts_used);
                break;
            } else if (guess > secret_number) {
                printf("Hint: Too HIGH! Try a smaller number.\n");
            } else {
                printf("Hint: Too LOW! Try a larger number.\n");
            }
        }

        if (!won) {
            printf("\nOut of attempts! You lost this round.\n");
            printf("The secret number was: %d\n", secret_number);
        }

        score = calculate_score(config, attempts_used, won);
        printf("----------------------------------------\n");
        printf("Result : %s\n", won ? "WIN" : "LOSS");
        printf("Level  : %s\n", config.label);
        printf("Tries  : %d / %d\n", attempts_used, config.max_attempts);
        printf("Score  : %d\n", score);
        printf("----------------------------------------\n");

        play_again = get_valid_int_in_range(
            "Play another round? (1 = Yes, 0 = Back to Main Menu): ", 0, 1);
    }
}
