# CS210-Final-Project-3

# Space Invader: Data Structure Learning Lab

**Author:** Matthew Woo  
**Course:** CS 210 – Data Structures  
**Language:** C++17

## Problem and solution

Students may understand data structure definitions but struggle to see how they work in real applications. This terminal-based Space Invaders game helps students learn by displaying actual data structures and their operations during gameplay.

## Features

- Play Space Invaders in normal or learning mode.
- View live data structures, operation history and time complexity explanations.
- Explore searching, sorting, graph traversal and a FIFO quiz.
- Track scores, achievements, enemy priorities and shields.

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
| `main.cpp` | Menu and input |
| `game.h` | Game logic and learning features |
| `structures.h` | Original checkpoint data structures |
| `learning_structures.h` | Additional data structures |
| `algorithms.h` | Searching and sorting |
| `tests.cpp` | Automated tests |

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

Here, n is the number of items,

h is BST height, 

V is vertices, 

E is edges, 

and R × C is board size (9 × 9). 

The hash table and set have five buckets: lookup is O(1) with short chains, but O(n) in the worst case and not guaranteed constant as n grows. Costs describe individual operations, assuming constant-size items, not an entire game turn or dashboard refresh.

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

**VS Code (macOS / Windows / Linux)**

1. Install the Microsoft C/C++ extension and a C++17-compatible compiler.

2. Open the project folder in VS Code.

3. Open tests.cpp to run the automated tests.

4. Click Run C/C++ File in the upper-right corner.

5. Select the installed compiler if prompted.

6. View the output and interact with the program in the integrated terminal.

7. Ensure the compiler configuration uses -std=c++17.

_Note: Run main.cpp and tests.cpp separately because both contain a main() function._

The tests cover shot removal, FIFO/wraparound, hash collisions, gameplay boundaries and wave progression, additional learning structures, and search/sort correctness. The program stops at the first failed assertion.

### Test results

<!-- Add your own automated test results, gameplay observations and screenshots here. -->

## Limitations

Turn-based terminal display, vertical enemy paths, session-only scores and a FIFO quiz. Learning effectiveness has not been measured with students.

## AI Disclosure
