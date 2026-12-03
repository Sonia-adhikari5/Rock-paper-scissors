/*
 * Rock Paper Scissors in C
 *
 * Usage: ./rps [wins_needed] [seed]
 *   wins_needed  rounds a side must win to take the match (1-10, default 3)
 *   seed         number that fixes the computer's random moves (useful for testing)
 *
 * Type r, p or s to play and q to quit.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "rps.h"

#define MAX_ROUNDS 50
#define DEFAULT_TARGET 3
#define LINE_SIZE 64

static void print_banner(int target);
static void print_summary(const int player_moves[], const int computer_moves[],
                          const int results[], int rounds);

int main(int argc, char *argv[])
{
    int target = DEFAULT_TARGET;
    unsigned int seed = (unsigned int)time(NULL);

    /* Arrays that remember every round so a summary can be printed at the end. */
    int player_moves[MAX_ROUNDS];
    int computer_moves[MAX_ROUNDS];
    int results[MAX_ROUNDS];

    int rounds = 0;
    int player_score = 0;
    int computer_score = 0;
    char line[LINE_SIZE];

    if (argc > 1) {
        target = atoi(argv[1]);
        if (target < 1 || target > 10) {
            fprintf(stderr, "wins_needed must be between 1 and 10.\n");
            return 1;
        }
    }
    if (argc > 2) {
        seed = (unsigned int)atoi(argv[2]);
    }
    srand(seed);

    print_banner(target);

    while (player_score < target && computer_score < target && rounds < MAX_ROUNDS) {
        printf("\nRound %d  [You %d - %d Computer]\n", rounds + 1, player_score, computer_score);
        printf("Your move (r/p/s, q to quit): ");

        /* fgets reads a whole line safely; it returns NULL at end of input. */
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\nInput ended, stopping the game.\n");
            break;
        }
        /* If the line was longer than the buffer, throw away the rest of it so the
           leftover characters are not mistaken for the next move. */
        if (strchr(line, '\n') == NULL) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
        }
        if (line[0] == 'q' || line[0] == 'Q') {
            printf("You quit the game.\n");
            break;
        }

        int player = parse_choice(line[0]);
        if (player == INVALID) {
            printf("Please type r, p, s or q.\n");
            continue; /* an invalid entry does not count as a round */
        }

        int computer = computer_choice();
        int result = decide_winner(player, computer);

        printf("You chose %s, computer chose %s: ", choice_name(player), choice_name(computer));
        if (result == DRAW) {
            printf("draw.\n");
        } else if (result == PLAYER_WINS) {
            printf("you win this round!\n");
            player_score++;
        } else {
            printf("computer wins this round.\n");
            computer_score++;
        }

        player_moves[rounds] = player;
        computer_moves[rounds] = computer;
        results[rounds] = result;
        rounds++;
    }

    if (player_score == target) {
        printf("\nYou won the match %d-%d. Well played!\n", player_score, computer_score);
    } else if (computer_score == target) {
        printf("\nThe computer won the match %d-%d. Better luck next time.\n",
               computer_score, player_score);
    }

    print_summary(player_moves, computer_moves, results, rounds);
    return 0;
}

static void print_banner(int target)
{
    printf("=== Rock Paper Scissors ===\n");
    printf("First to %d round wins takes the match.\n", target);
}

/* Loops over the arrays to count results and list every round played. */
static void print_summary(const int player_moves[], const int computer_moves[],
                          const int results[], int rounds)
{
    int wins = 0;
    int losses = 0;
    int draws = 0;

    if (rounds == 0) {
        printf("No rounds were played.\n");
        return;
    }

    printf("\n--- Match summary ---\n");
    for (int i = 0; i < rounds; i++) {
        const char *outcome;
        if (results[i] == PLAYER_WINS) {
            outcome = "win";
            wins++;
        } else if (results[i] == COMPUTER_WINS) {
            outcome = "loss";
            losses++;
        } else {
            outcome = "draw";
            draws++;
        }
        printf("Round %2d: %-8s vs %-8s -> %s\n", i + 1,
               choice_name(player_moves[i]), choice_name(computer_moves[i]), outcome);
    }
    printf("Rounds played: %d | Wins: %d | Losses: %d | Draws: %d\n", rounds, wins, losses, draws);
}
