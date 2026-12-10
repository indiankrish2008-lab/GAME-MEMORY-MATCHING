#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

#define MAX_NAME 50

// Structure which is used to store best score
struct BestScore {
    int attempts;
    double time;
    char name[MAX_NAME];
};

struct BestScore bestScores[3];

// To clear terminal using skipping lines (works on most terminals)
void clearScreen() {
    for (int i = 0; i < 50; i++) {
        printf("\n");
    }
}

// Press ENTER to continue
void pauseGame() {
    printf("\nPress ENTER to continue...");
    getchar();
}

// Load saved scores from file
void loadScores() {
    FILE *fp = fopen("scorecard.txt", "r");

    for (int i = 0; i < 3; i++) {
        bestScores[i].attempts = -1;
        bestScores[i].time = 0;
        strcpy(bestScores[i].name, "None");
    }

    if (fp == NULL)
        return;

    char line[100];

    for (int i = 0; i < 3; i++) {
        if (fgets(line, sizeof(line), fp)) {
            sscanf(line, "%d|%lf|%49[^\n]",
                   &bestScores[i].attempts,
                   &bestScores[i].time,
                   bestScores[i].name);
        }
    }

    fclose(fp);
}

// To save the best scores 
void saveScores() {
    FILE *fp = fopen("scorecard.txt", "w");

    if (fp == NULL) {
        printf("Unable to save scorecard.\n");
        return;
    }

    for (int i = 0; i < 3; i++) {
        fprintf(fp, "%d|%.2f|%s\n",
                bestScores[i].attempts,
                bestScores[i].time,
                bestScores[i].name);
    }

    fclose(fp);
}

// To display scorecard
void showScorecard() {
    clearScreen();

    printf("\n========================================\n");
    printf("              SCORECARD\n");
    printf("========================================\n");

    char *levels[] = {"Easy", "Medium", "Hard"};

    for (int i = 0; i < 3; i++) {
        printf("\n%s Mode\n", levels[i]);
        printf("----------------------------------------\n");

        if (bestScores[i].attempts == -1) {
            printf("No record yet.\n");
        }
        else {
            printf("Player: %s\n", bestScores[i].name);
            printf("Best Attempts: %d\n",
                   bestScores[i].attempts);
            printf("Best Time: %.0f seconds\n",
                   bestScores[i].time);
        }
    }

    printf("\n========================================\n");

    pauseGame();
}

// To update the best score
void updateBestScore(int level, int attempts,
                     double totalTime, char playerName[]) {

    if (bestScores[level].attempts == -1 ||
        attempts < bestScores[level].attempts ||
        (attempts == bestScores[level].attempts &&
         totalTime < bestScores[level].time)) {

        bestScores[level].attempts = attempts;
        bestScores[level].time = totalTime;

        strcpy(bestScores[level].name, playerName);

        saveScores();

        printf("\n*** NEW BEST SCORE! ***\n");
    }
}

// To shuffle cards randomly
void shuffleCards(char cards[16][10], int totalCards) {
    char temp[10];
    int j;

    for (int i = totalCards - 1; i > 0; i--) {
        j = rand() % (i + 1);

        strcpy(temp, cards[i]);
        strcpy(cards[i], cards[j]);
        strcpy(cards[j], temp);
    }
}

// To display game board
void displayBoard(char cards[16][10], int visible[16],
                  int rows, int cols) {

    printf("\n");

    for (int i = 0; i < rows; i++) {
        printf("+");

        for (int j = 0; j < cols; j++)
            printf("----------+");

        printf("\n|");

        for (int j = 0; j < cols; j++) {
            int idx = i * cols + j;

            if (visible[idx])
                printf(" %2d: %-4s |", idx + 1, cards[idx]);
            else
                printf(" %2d: %-4s |", idx + 1, "??");
        }

        printf("\n");
    }

    printf("+");

    for (int j = 0; j < cols; j++)
        printf("----------+");

    printf("\n\n");
}

// To display final results
void showResult(char playerName[], int attempts,
                double totalTime, int totalPairs) {

    printf("\n================================\n");
    printf("       GAME COMPLETED!\n");
    printf("================================\n");

    printf("Player: %s\n", playerName);
    printf("Pairs matched: %d\n", totalPairs);
    printf("Attempts: %d\n", attempts);
    printf("Time taken: %.0f seconds\n", totalTime);

    printf("================================\n");

    if (attempts == totalPairs)
        printf("PERFECT GAME! EXCELLENT MEMORY!\n");
    else if (attempts <= totalPairs + 2)
        printf("EXCELLENT PERFORMANCE!\n");
    else if (attempts <= totalPairs + 4)
        printf("GOOD PERFORMANCE!\n");
    else
        printf("KEEP PRACTICING!\n");

    printf("================================\n");
}

// Main gameplay function
void playGame(int rows, int cols, char symbols[][10],
              int numSymbols, char playerName[], int level) {

    int totalCards = rows * cols;
    int pairs = totalCards / 2;

    char cards[16][10];
    int visible[16] = {0};

    // Create matching pairs
    for (int i = 0; i < pairs; i++) {
        strcpy(cards[2 * i], symbols[i]);
        strcpy(cards[2 * i + 1], symbols[i]);
    }

    // Shuffle cards
    shuffleCards(cards, totalCards);

    int first, second;
    int attempts = 0;
    int matchedPairs = 0;

    time_t start, end;

    start = time(NULL);

    while (matchedPairs < pairs) {

        clearScreen();

        printf("Player: %s\n", playerName);
        printf("Difficulty: %dx%d\n", rows, cols);
        printf("Pairs matched: %d/%d\n",
               matchedPairs, pairs);
        printf("Attempts: %d\n", attempts);

        displayBoard(cards, visible, rows, cols);

        // First selection
        printf("Select first card (1-%d): ", totalCards);
        scanf("%d", &first);
        getchar();

        if (first < 1 || first > totalCards ||
            visible[first - 1]) {

            printf("Invalid selection. Try again.\n");
            pauseGame();
            continue;
        }

        // Second selection
        printf("Select second card (1-%d): ", totalCards);
        scanf("%d", &second);
        getchar();

        if (second < 1 || second > totalCards ||
            second == first || visible[second - 1]) {

            printf("Invalid selection. Try again.\n");
            pauseGame();
            continue;
        }

        first--;
        second--;

        visible[first] = 1;
        visible[second] = 1;

        attempts++;

        clearScreen();
        displayBoard(cards, visible, rows, cols);

        // Check matching pair
        if (strcmp(cards[first], cards[second]) == 0) {

            printf("\n*** MATCH FOUND! ***\n");
            printf("You found a pair of %s!\n", cards[first]);

            matchedPairs++;

            // Wait before continuing
            pauseGame();

        }
        else {

            printf("\nNo match! (%s vs %s)\n",
                   cards[first], cards[second]);

            pauseGame();

            visible[first] = 0;
            visible[second] = 0;
        }
    }

    end = time(NULL);

    double totalTime = difftime(end, start);

    clearScreen();

    // Reveal all cards after completion
    for (int i = 0; i < totalCards; i++)
        visible[i] = 1;

    displayBoard(cards, visible, rows, cols);

    showResult(playerName, attempts, totalTime, pairs);

    // Update best score
    updateBestScore(level, attempts, totalTime, playerName);

    pauseGame();
}

// EASY - 2x2
void easyGame(char playerName[]) {

    char symbols[2][10] = {
        "\u2666", "\u2663"
    };

    playGame(2, 2, symbols, 2, playerName, 0);
}

// MEDIUM - 2x4
void mediumGame(char playerName[]) {

    char symbols[4][10] = {
        "\u2666", "\u2663", "\u2665", "\u2660"
    };

    playGame(2, 4, symbols, 4, playerName, 1);
}

// HARD - 4x4
void hardGame(char playerName[]) {

    char symbols[8][10] = {
        "\u2666", "\u2663", "\u2665", "\u2660",
        "\u2605", "\u25CF", "\u25B2", "\u25A0"
    };

    playGame(4, 4, symbols, 8, playerName, 2);
}

// Instructions
void instructions() {

    clearScreen();

    printf("\n========== INSTRUCTIONS ==========\n");
    printf("1. Choose a difficulty level.\n");
    printf("2. Select two cards per turn.\n");
    printf("3. Match identical symbols to keep them revealed.\n");
    printf("4. Wrong match = cards flip back.\n");
    printf("5. Match all the pairs to win.\n");
    printf("6. Fewer attempts = better score!\n");
    printf("==================================\n");

    pauseGame();
}

// Difficulty menu
void difficultyMenu(char playerName[]) {

    int choice;

    clearScreen();

    printf("\n========== SELECT DIFFICULTY ==========\n");
    printf("1. Easy   (2x2) - 2 pairs\n");
    printf("2. Medium (2x4) - 4 pairs\n");
    printf("3. Hard   (4x4) - 8 pairs\n");
    printf("4. Back to Menu\n");
    printf("=======================================\n");

    printf("Enter choice: ");
    scanf("%d", &choice);
    getchar();

    switch (choice) {

        case 1:
            easyGame(playerName);
            break;

        case 2:
            mediumGame(playerName);
            break;

        case 3:
            hardGame(playerName);
            break;

        case 4:
            return;

        default:
            printf("Invalid choice.\n");
            pauseGame();
    }
}

// Final main menu
void mainMenu() {

    clearScreen();

    printf("\n====================================\n");
    printf("       MEMORY MATCHING GAME\n");
    printf("====================================\n");

    printf("1. Start Game\n");
    printf("2. Scorecard\n");
    printf("3. Instructions\n");
    printf("4. Exit\n");

    printf("====================================\n");
    printf("Enter choice: ");
}

int main() {
    // Enable UTF-8 symbols in the Windows console
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);


    int choice = 0;
    char playerName[MAX_NAME];

    srand(time(NULL));

    // Load previous scores
    loadScores();

    while (choice != 4) {

        mainMenu();

        scanf("%d", &choice);
        getchar();

        switch (choice) {

            case 1:

                clearScreen();

                printf("Enter your player name: ");
                fgets(playerName, MAX_NAME, stdin);

                playerName[strcspn(playerName, "\n")] = '\0';

                if (strlen(playerName) == 0)
                    strcpy(playerName, "Player");

                difficultyMenu(playerName);
                break;

            case 2:
                showScorecard();
                break;

            case 3:
                instructions();
                break;

            case 4:
                clearScreen();
                printf("\nThank you for playing!\n\n");
                break;

            default:
                printf("Invalid choice.\n");
                pauseGame();
        }
    }

    return 0;
}