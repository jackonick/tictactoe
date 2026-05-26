# Tic-Tac-Toe in C++

Two-player tic-tac-toe in the terminal, built in C++ as a learning project. Every line written by hand — no AI-generated code.

---

## How It's Built

### Bottom-up function design

The project was built bottom-up: start with the function that has no dependencies, verify it works, then build the next thing on top of it. Never wrote `main()` first.

Order of construction:

1. `displayBoard` — takes a board, prints it. Depends on nothing.
2. `playerInput` — gets two numbers from the user and validates them.
3. `placeMove` — writes a symbol into a cell.
4. `checkWin` — inspects the board and returns who won (or `EMPTY` if nobody has).
5. `main()` — ties everything together with a game loop.

### File structure

```cpp
#include <iostream>
#include <string>

const char EMPTY = ' ';

char BOARD[3][3] = { /* all EMPTY */ };

void displayBoard(char board[3][3]);
void playerInput(int& row, int& col, char board[3][3]);
void placeMove(char board[3][3], int row, int col, char symbol);
char checkWin(char board[3][3]);

int main() {
    int r, c;
    char currentPlayer = 'X';

    for (int i = 0; i < 9; i++) {
        displayBoard(BOARD);
        playerInput(r, c, BOARD);
        placeMove(BOARD, r, c, currentPlayer);

        char result = checkWin(BOARD);
        if (result != EMPTY) {
            displayBoard(BOARD);
            std::cout << "Player " << result << " wins!\n";
            return 0;   // return, not break — exits the whole function
        }

        if (currentPlayer == 'X') currentPlayer = 'O';
        else currentPlayer = 'X';
    }

    displayBoard(BOARD);
    std::cout << "It's a draw!\n";
    return 0;
}
```

---

## Key Concepts Learned

### Pass by reference (`&`)

The trickiest concept of the project. `playerInput` needs to send row and col back to the caller, so those parameters use `&`:

```cpp
void playerInput(int& row, int& col, char board[3][3])
```

A reference is not a copy that gets synced — there's only one underlying variable. The `&` gives the function an alias for the caller's variable. Mental model: giving someone a key to your house. They rearrange the furniture in *your* house, not a copy of it.

**Rule:** use `&` when the function needs to modify the caller's variable. Don't use it otherwise — slapping `&` on everything dilutes the signal.

### Separation of concerns

Each function does one thing:

- `placeMove` places a symbol — it doesn't decide whose turn it is.
- `checkWin` checks for a winner — it doesn't announce anything.
- `playerInput` gets and validates input — it doesn't modify game state.
- `main()` is the only function that knows about the whole game.

Mixing concerns means you can't reuse or change anything independently.

### 2D arrays and nested loops

```cpp
for (int row = 0; row < 3; row++) {
    for (int col = 0; col < 3; col++) {
        // board[row][col]
    }
    std::cout << "\n";   // newline goes in the OUTER loop, after inner finishes
}
```

The newline placement is a real gotcha: if you put `endl` inside the inner loop, every cell ends up on its own line.

### Validation order matters

In `playerInput`, range is checked before checking if a cell is empty — because evaluating `board[5][5]` on a 3×3 board is undefined behavior. Cheap, safe checks always come first.

### `break` vs `return` in the game loop

Using `break` to exit the loop when someone wins still lets code *after* the loop run (the draw message). Using `return 0;` exits the entire function — so the draw line only fires when the loop completed naturally with no winner.

### Win-checking with transitivity

C++ doesn't let you chain equality: `a == b == c` doesn't mean what you think. Use transitivity:

```cpp
board[i][0] == board[i][1] && board[i][1] == board[i][2]
```

---

## What It Doesn't Have (Yet)

- **Input recovery** — if a player types `abc`, `cin` fails silently. Recovery needs `cin.clear()` and `cin.ignore()`.
- **AI opponent** — random or minimax-based single-player mode.
- **Replay loop** — "Play again? (y/n)".
- **Variable board size** — generalize to N×N.

None of these require throwing out what's built. Each one would add or extend functions.

---

## Building

Built with Visual Studio on Windows. Open `tictactoe.slnx` and run, or compile directly:

```
g++ tictactoe.cpp -o tictactoe
./tictactoe
```
