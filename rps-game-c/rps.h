#ifndef RPS_H
#define RPS_H

/* The three moves. Their numeric order matters: each move beats the one before it
   (Paper beats Rock, Scissors beats Paper, Rock beats Scissors, wrapping around). */
#define ROCK 0
#define PAPER 1
#define SCISSORS 2
#define INVALID -1

/* Possible results of one round. */
#define DRAW 0
#define PLAYER_WINS 1
#define COMPUTER_WINS 2

/* Turns a typed letter (r, p or s, upper or lower case) into a move, or INVALID. */
int parse_choice(char c);

/* Returns the printable name of a move, for example "Rock". */
const char *choice_name(int choice);

/* Decides one round. Returns DRAW, PLAYER_WINS or COMPUTER_WINS. */
int decide_winner(int player, int computer);

/* Picks a random move for the computer. Call srand() once before using it. */
int computer_choice(void);

#endif
