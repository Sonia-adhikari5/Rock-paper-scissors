#include <ctype.h>
#include <stdlib.h>

#include "rps.h"

/* An array of strings indexed by the move number: NAMES[ROCK] is "Rock". */
static const char *NAMES[3] = {"Rock", "Paper", "Scissors"};

int parse_choice(char c)
{
    switch (tolower((unsigned char)c)) {
    case 'r':
        return ROCK;
    case 'p':
        return PAPER;
    case 's':
        return SCISSORS;
    default:
        return INVALID;
    }
}

const char *choice_name(int choice)
{
    if (choice < ROCK || choice > SCISSORS) {
        return "Unknown";
    }
    return NAMES[choice];
}

int decide_winner(int player, int computer)
{
    if (player == computer) {
        return DRAW;
    }

    /* Moves are numbered so that each one beats the one before it.
       If the player is exactly one step ahead of the computer (wrapping around
       after Scissors), the player wins; otherwise the computer wins. */
    if ((player - computer + 3) % 3 == 1) {
        return PLAYER_WINS;
    }
    return COMPUTER_WINS;
}

int computer_choice(void)
{
    return rand() % 3;
}
