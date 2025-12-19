# Wordle Mini Project (C)

## Description
This is a Wordle game implemented in C as a mini project.
The project includes:
- A playable Wordle game
- A solver program
- Dictionary-based word loading
- Modular and clean C code

## Project Structure
wordle-project/
├── bin/ # Compiled executables
├── src/ # Source files
├── include/ # Header files
├── dict/ # Dictionary files
├── tests/ # Tests (if any)
├── report/ # Project report
├── Makefile
└── README.md


## Compilation
To compile the project:

```bash
make

To clean compiled files:

bash
make clean

Run the game:

bash
./bin/main_game

Run the solver:

bash
./bin/solver
```


Requirements:

GCC
Make

Authors:

Hadil Khalfoun
lina maria boumediene
amina manar rouibah

Execution example:

```
➜  wordle-project nano src/wordle.c

➜  wordle-project make clean
make

gcc -Wall -Wextra -std=c11 -I./src -o bin/main_game src/main_game.c src/wordle.c src/utils.c
gcc -Wall -Wextra -std=c11 -I./src -o bin/solver src/solver.c src/wordle.c src/utils.c
➜  wordle-project ./bin/main_game

Welcome to Wordle!
Guess the 5-letter word.

Attempt 1/6: diale
Not in dictionary.

Attempt 1/6: raise
  r     a     i     s     e   

Attempt 2/6: check
  c     h     e     c     k   

Attempt 3/6: cloud
  c     l   ( o ) ( u )   d   

Attempt 4/6: mouth
  m   [ o ] [ u ]   t     h   

Attempt 5/6: bourn 
Please enter a 5-letter alphabetic word.

Attempt 5/6: Please enter a 5-letter alphabetic word.

Attempt 5/6: pound
  p   [ o ] [ u ] [ n ]   d   

Attempt 6/6: found
  f   [ o ] [ u ] [ n ]   d   
Out of attempts. The word was: young
➜  wordle-project ./bin/solver

Solver is trying to guess the word...
Attempt 1: aback →   a     b     a     c     k   
Attempt 2: defer →   d     e     f     e     r   
Attempt 3: ghost →   g   [ h ]   o     s   ( t ) 
Attempt 4: thump → [ t ] [ h ] [ u ] [ m ] [ p ] 
Solver guessed the word in 4 attempts!
