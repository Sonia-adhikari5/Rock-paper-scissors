/* Simple self-checking tests for the game logic. Prints PASS/FAIL and sets the exit code. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rps.h"

static int passed = 0;
static int failed = 0;

static void check(int condition, const char *name)
{
    if (condition) {
        passed++;
        printf("PASS  %s\n", name);
    } else {
        failed++;
        printf("FAIL  %s\n", name);
    }
}

int main(void)
{
    /* Every one of the nine move combinations. */
    check(decide_winner(ROCK, ROCK) == DRAW, "rock vs rock is a draw");
    check(decide_winner(PAPER, PAPER) == DRAW, "paper vs paper is a draw");
    check(decide_winner(SCISSORS, SCISSORS) == DRAW, "scissors vs scissors is a draw");
    check(decide_winner(PAPER, ROCK) == PLAYER_WINS, "paper beats rock");
    check(decide_winner(SCISSORS, PAPER) == PLAYER_WINS, "scissors beats paper");
    check(decide_winner(ROCK, SCISSORS) == PLAYER_WINS, "rock beats scissors");
    check(decide_winner(ROCK, PAPER) == COMPUTER_WINS, "rock loses to paper");
    check(decide_winner(PAPER, SCISSORS) == COMPUTER_WINS, "paper loses to scissors");
    check(decide_winner(SCISSORS, ROCK) == COMPUTER_WINS, "scissors loses to rock");

    /* Input parsing. */
    check(parse_choice('r') == ROCK && parse_choice('R') == ROCK, "parse r and R");
    check(parse_choice('p') == PAPER && parse_choice('P') == PAPER, "parse p and P");
    check(parse_choice('s') == SCISSORS && parse_choice('S') == SCISSORS, "parse s and S");
    check(parse_choice('x') == INVALID && parse_choice('1') == INVALID, "reject other characters");

    /* Names. */
    check(strcmp(choice_name(ROCK), "Rock") == 0, "name of rock");
    check(strcmp(choice_name(SCISSORS), "Scissors") == 0, "name of scissors");
    check(strcmp(choice_name(99), "Unknown") == 0, "unknown name for bad value");

    /* The computer only ever picks a valid move, and eventually picks all three. */
    int seen[3] = {0, 0, 0};
    int all_valid = 1;
    srand(1);
    for (int i = 0; i < 300; i++) {
        int c = computer_choice();
        if (c < ROCK || c > SCISSORS) {
            all_valid = 0;
        } else {
            seen[c]++;
        }
    }
    check(all_valid, "computer always picks a valid move");
    check(seen[ROCK] > 0 && seen[PAPER] > 0 && seen[SCISSORS] > 0,
          "computer picks all three moves over 300 tries");

    printf("\n%d passed, %d failed\n", passed, failed);
    return failed == 0 ? 0 : 1;
}
