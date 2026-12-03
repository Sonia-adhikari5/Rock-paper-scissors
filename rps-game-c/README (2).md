# Rock Paper Scissors in C

A small command-line game written in standard C (C99). You play against the computer; the first side to win the chosen number of rounds takes the match, and a summary of every round is printed at the end.

**Author:** Sonia Adhikari (02250371), 2SWE
**Module:** IDE202 Software Engineering Internship, C Programming Fundamentals

## What it demonstrates

- **Variables and data types:** int scores, char input, unsigned int random seed.
- **Conditional statements:** if/else and switch decide the winner and handle input.
- **Loops:** a while loop runs the match; for loops print the summary.
- **Functions:** game logic lives in `rps.c`, input/output in `main.c`.
- **Arrays:** history arrays record every round, and an array of strings holds the move names.
- **Safe input:** `fgets` reads a whole line, so long or odd input cannot overflow the buffer.

## Build and run

Requires gcc and make.

```bash
make        # build the game and the tests
make test   # run the 18 tests
./rps       # first to 3 wins
./rps 5     # first to 5 wins
./rps 3 42  # fixed random seed, repeatable game
```

Type `r`, `p` or `s` to play and `q` to quit.

## Example

```text
Round 2  [You 0 - 0 Computer]
Your move (r/p/s, q to quit): You chose Paper, computer chose Rock: you win this round!
...
--- Match summary ---
Round  1: Rock     vs Rock     -> draw
Round  2: Paper    vs Rock     -> win
Rounds played: 2 | Wins: 1 | Losses: 0 | Draws: 1
```

## How the winner is decided

Moves are numbered Rock 0, Paper 1, Scissors 2, so each move beats the one before it. If `(player - computer + 3) % 3 == 1` the player wins, if the moves are equal it is a draw, and otherwise the computer wins. The `+ 3` keeps the result non-negative when the numbers wrap around.

## Files

```text
rps.h          constants and function declarations
rps.c          move parsing, names, winner logic, computer move
main.c         game loop, input, summary
test_rps.c     18 self-checking tests (all 9 move combinations, parsing, names, random range)
Makefile       build, test, run, clean
.github/workflows/ci.yml   builds with warnings on and runs tests on every push
```

## Limitations and ideas

- The computer picks uniformly at random; it could instead learn from the player's history.
- Rounds are stored in fixed-size arrays (50 rounds maximum).
- Next steps: best-of-N option flag, a score file saved between games, a version using structs for each round.


