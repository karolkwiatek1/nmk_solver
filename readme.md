# Generalized Tic-Tac-Toe Solver (NMK Game)

## Overview

This project implements a **generalized Tic-Tac-Toe engine** based on the **M,n,k-game** model, along with a **game solver using the Minimax algorithm**.

The game is defined by three parameters:

- **N** – number of rows  
- **M** – number of columns  
- **K** – number of consecutive symbols required to win  

Players alternate placing their marks on the board:

- `1` – First player  
- `2` – Second player  
- `0` – Empty cell  

The goal is to determine all possible moves or compute the optimal outcome of a given game state.

---

## Features

### 1. Game Engine

The engine supports:

- Generating all possible moves from a given board state
- Detecting:
  - Win (horizontal, vertical, diagonal)
  - Draw (full board with no winner)
- Deterministic move ordering:
  - Row-by-row (top-left → bottom-right)

---

### 2. Solver (Minimax)

The solver evaluates a game state assuming **optimal play by both players**.

Possible outcomes:

- `FIRST_PLAYER_WINS`
- `SECOND_PLAYER_WINS`
- `BOTH_PLAYERS_TIE`

---

## Supported Commands

The program reads commands from **standard input**.

### Generate all possible moves

``` text
GEN_ALL_POS_MOV N M K ACTIVE_PLAYER
<board>
```

### Generate moves with early termination

```text
GEN_ALL_POS_MOV_CUT_IF_GAME_OVER N M K ACTIVE_PLAYER
<board>
```

### Solve game state

```text
SOLVE_GAME_STATE N M K ACTIVE_PLAYER
<board>
```

---

## Example

### Input

```text
GEN_ALL_POS_MOV 3 3 3 1
0 0 0
0 0 0
0 0 0
```

### Output

```text
9
1 0 0
0 0 0
0 0 0
...
```

---

## Implementation Details

### Board Representation

The board is implemented as a dynamically allocated 2D array:  
`int** arr;`

Possible moves are stored as:  
`int*** possibleMoves;`

---

## Key Functions

### Move Generation

- `GEN_ALL_POS_MOV`  
  Generates all legal moves.

- `GEN_ALL_POS_MOV_CUT_IF_GAME_OVER`  
  Optimized version that:
  - Stops early if a winning move is found
  - Returns only the first winning (or decisive) state

---

### Game Evaluation

- `checkIfGameWon`  
  Detects a winner by scanning in 4 directions:
  - Horizontal
  - Vertical
  - Two diagonals

- `checkIfTie`  
  Checks if the board is full and no winner exists

---

### Solver

- `SOLVE_GAME_STATE2`  
  Recursive Minimax-based solver with optimizations

---

## Optimizations

This implementation includes several important optimizations:

### 1. Early Termination in Move Generation

`GEN_ALL_POS_MOV_CUT_IF_GAME_OVER`:

- If a move immediately wins the game, all other moves are discarded
- Reduces branching factor significantly

---

### 2. Pruning in Minimax

Inside `SOLVE_GAME_STATE2`:  

```c++
if (best == playerToScore(activePlayer)) break;
```

- Stops exploring further moves once the optimal outcome is found
- Equivalent to a simplified **alpha-beta pruning**

---

### 3. Immediate Terminal State Detection

Before recursion:

```c++
int score = checkIfGameWon(arr, n, m, k);
```

- Avoids unnecessary recursive calls
- Handles win/tie instantly

---

### 4. Deterministic Move Ordering

Moves are generated top to bottom, and left to right.

This ensures:

- Predictable behavior
- Consistent pruning efficiency

---

### 5. Reduced Memory Exploration

- Only valid board states are allocated
- Unused states remain `NULL`
- Memory is freed after use to avoid leaks

---

## Complexity

- **Move generation:**  
  O(N * M)

- **Minimax (worst case):**  
  O(b^d), where:
  - b – branching factor
  - d – depth of game tree  

Optimizations significantly reduce practical runtime.

---

## Build & Run

### Compile

```bash
g++ -O2 -o nmk_solver main.cpp
```

### Run

You can run the executable and provide input manually or via a file:

```bash
./nmk_solver < input.txt
```

---

## Notes

- Designed for educational purposes (game trees, Minimax)
- Works for arbitrary board sizes (within memory limits)
- No heuristic evaluation – full game tree search

---

## Possible Improvements

- Full alpha-beta pruning
- Memoization (transposition table)
- Heuristic evaluation for large boards
- Bitboard representation for performance
