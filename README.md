# Project_Number_Quest
Number Quest is a console-based number-guessing game developed in C as a mini project for FOCP-I. Designed around a clean, menu-driven structure, the game allows players to read instructions, start a new round, replay after finishing a game, or exit cleanly.
# Number Quest

A console-based number-guessing game written in C for FOCP-I, featuring Easy, Medium, and Hard difficulty levels, higher/lower hints, input validation, and score tracking.

## Team Members
- **Rishabh Yadav** – '26CSU256' – Game loop, difficulty & scoring logic
- **Ayush** – '26CSU317' – Input validation, menu & UI flow
- **Harsh** – '26CSU329' – Testing, screenshots & documentation

## Features
- Menu-driven console interface with game instructions, play, and exit options
- Three difficulty levels (**Easy**, **Medium**, **Hard**) with distinct ranges and attempt limits
- Random secret number generation using `srand()` and `rand()`
- Real-time **too high** / **too low** hints and attempt tracking
- Input validation to handle invalid or out-of-range inputs safely
- Final score calculation and replay option after each round

## How to Compile and Run

### Using GCC (Linux / macOS / MinGW)
```bash
gcc -Wall main.c -o number_quest
./number_quest
