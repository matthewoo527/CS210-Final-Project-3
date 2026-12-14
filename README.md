# CS 210 Final Project: Space Invaders

**Author:** Matthew Woo  
**Course:** CS 210 – Data Structures  
**Language:** C++17

## Problem and solution

Students may understand data structure definitions but struggle to see how they work in real applications. This terminal-based Space Invaders game helps students learn by displaying actual data structures and their operations during gameplay.

## Features
- Play Space Invaders in normal or learning mode.
- Complete five waves to win the game.
- View live data structures, operation history and time complexity explanations.
- Explore searching, sorting, BFS and DFS graph traversal.
- Take an interactive FIFO quiz (k) to predict which enemy will spawn next, receive immediate feedback and track answer accuracy.
- Review previous actions using the stack and navigate operation history.
- Track scores, achievements, enemy priorities and shield inventory.

## Build and run

Requires a C++17 compiler (GCC or Clang). No external libraries or GUI are needed.

In VS Code, install the Microsoft C/C++ extension and a C++ compiler, open the project folder, and select **Terminal > New Terminal**. Run the following commands in the terminal (or any system terminal).

**macOS / Linux:**

```sh
c++ -std=c++17 main.cpp -o space-invader
./space-invader
```

**Windows (MinGW, PowerShell):**

```powershell
g++ -std=c++17 main.cpp -o space-invader.exe
.\space-invader.exe
```
**VS Code (macOS / Windows / Linux)**

1. Install the Microsoft C/C++ extension and a C++17-compatible compiler.

2. Open the project folder in VS Code.

3. Open main.cpp to run the game or tests.cpp to run the automated tests.

4. Click Run C/C++ File in the upper-right corner.

5. Select the installed compiler if prompted.

6. View the output and interact with the program in the integrated terminal.

7. Ensure the compiler configuration uses -std=c++17.

_Note: Run main.cpp and tests.cpp separately because both contain a main() function._

## Usage

Select `1` for learning mode, `2` for normal mode, or `0` to exit. Enter one command per line.

Survive five waves (3, 4, 5, 6 and 7 enemies). Clearing Wave 5 with health remaining wins the game; reaching zero health loses. Destroying all 25 enemies earns 250 points. Both outcomes display a final summary and return to the menu. Press q to quit a game early, then 0 to exit the application.

| Command | Action |
|---|---|
| `a` / `d` | Move left / right |
| `f` | Fire |
| `af` / `df` | Move and fire |
| Enter (empty line) | Wait |
| `i` / `g` / `s` | Inspect structures / graph / sorting and searching |
| `k` | Answer FIFO quiz |
| `r` | Pop latest action for review (not undo) |
| `p` / `n` | Previous / next history entry |
| `l` / `t` / `h` | View score tree / target hint / use shield |
| `q` | Return to menu |

## Source files

| File | Purpose |
|---|---|
| [main.cpp](main.cpp) | Menu and input |
| [game.h](game.h) | Game logic and learning features |
| [structures.h](structures.h) | Original checkpoint data structures |
| [learning_structures.h](learning_structures.h) | Additional data structures |
| [algorithms.h](algorithms.h) | Searching and sorting |
| [tests.cpp](tests.cpp) | Automated tests |

## Data structures and algorithms

| Data structure | Purpose | Time complexity | Space |
|---|---|---|---|
| Struct / array | Records and board | Field/index access O(1) | O(1) per record; O(R × C) board |
| Vector | Active enemy IDs | Append amortized O(1); erase O(n) | O(n) |
| Circular linked list | Active shots | Tail insert O(1); remove spent shots O(n) | O(n) |
| Singly linked list | Processed events, BFS queue | Append / remove front O(1) | O(n) |
| Doubly linked list | Operation history | Append / next / previous O(1) | O(n) |
| Stack | LIFO action review | Push / pop O(1) | O(1), fixed 20 slots |
| Queue | Enemy spawning, BFS | Enqueue / dequeue O(1) | O(1) spawn queue (8 slots); O(n) BFS queue |
| Deque | Urgent and normal events | Push amortized O(1), resize O(n); pop O(1) | O(n) capacity |
| Hash table / dictionary | Enemy lookup | Find / insert / remove O(n) worst case | O(n) |
| Binary search tree | Completed-wave scores | Insert / search O(h); inorder O(n) | O(n) |
| Heap / priority queue | Threat ranking | Push O(log n) amortized; pop O(log n); peek O(1) | O(n) |
| Graph | Movement and traversal | BFS / DFS O(V + E) | O(V + E) |
| Set | Unique achievements | Add / contains O(n) worst case | O(n) |
| Bag | Duplicate shields | Add amortized O(1); remove O(n) | O(n) |

Notation:

n: Number of elements

h: Height of the BST

V: Number of vertices

E: Number of edges

R × C: Board dimensions (9 × 9)

Complexities describe individual operations rather than an entire game turn. The hash table and set use five buckets with separate chaining, resulting in O(n) worst-case lookup. 

| Algorithm | Time (worst case) | Auxiliary space |
|---|---|---|
| Linear search | O(n) | O(1) |
| Recursive binary search | O(log n) | O(log n) |
| Rotated array search | O(n) with duplicates; O(log n) without | O(1) |
| Insertion / selection sort | O(n²) | O(1) |
| Merge sort | O(n log n) | O(n) |
| Quick sort | O(n²); average O(n log n) | O(n) worst case |
| BFS / DFS | O(V + E) | O(V) |

Selection, merge and quick sort are exercised in automated tests rather than gameplay.

## Testing

Compile `tests.cpp` separately from `main.cpp` because both contain `main()`.

**macOS / Linux:**

```sh
c++ -std=c++17 tests.cpp -o space-invader-tests
./space-invader-tests
```

**Windows (MinGW, PowerShell):**

```powershell
g++ -std=c++17 tests.cpp -o space-invader-tests.exe
.\space-invader-tests.exe
```

**VS Code (macOS / Windows / Linux):**

Open tests.cpp and select Run C/C++ File in the upper-right corner. The test results will appear in the integrated terminal.

Ensure the compiler uses C++17. Compile main.cpp and tests.cpp separately because both contain a main() function.

The tests cover shot removal, FIFO/wraparound, hash collisions, gameplay boundaries and wave progression, additional learning structures, and search/sort correctness. The program stops at the first failed assertion.

### Test results

```
PASS shot list
PASS spawn queue
PASS enemy table
PASS gameplay (original checkpoint sequence)
PASS five-wave victory and replay
PASS learning structures
PASS algorithms
ALL 90 assertions passed
```

Screenshot:

<img width="367" height="114" alt="Screenshot 2026-12-13 at 23 54 51" src="https://github.com/user-attachments/assets/cdf1f962-e033-4c40-b0a6-4030dce80b39" />

### Test Gameplay

Screenshot:

<img width="444" height="674" alt="Screenshot 2026-12-14 at 00 09 47" src="https://github.com/user-attachments/assets/06ede026-62db-4c5f-bf47-1ef3a6cd91d9" />

The full game play log is at [test_results.txt](test_results.txt)

## Limitations

- The game uses a turn-based terminal interface.
- Enemies follow fixed vertical movement patterns, making their movements predictable after multiple playthroughs.
- Scores are not saved between sessions.
- The educational quiz is limited to FIFO concepts.
- Learning effectiveness has not been evaluated with students.

## AI Disclosure
I used ChatGPT to help me create the base code, and used the implementation from the course. It also helped me implement all the game's data structures.
