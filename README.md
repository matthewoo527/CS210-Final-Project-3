# CS210-Final-Project-3

# Space Invader: Data Structure Learning Lab

CS 210

Matthew Woo

C++17

## Problem and solution

Students may understand the definitions of data structures but find it difficult to see how they work together in a real program. This terminal game makes the data stored by a running application visible. Players can observe actual inserts, removals, queue order, hash collisions, search and sort comparisons, and graph paths. A FIFO prediction quiz gives immediate feedback. The game advances one turn per gameplay command so students have time to inspect changes.

## Build and run

Open a terminal in this directory. On macOS or Linux:

```sh
c++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o space-invader
./space-invader
```

On Windows with a C++17 compiler such as MinGW g++:

```sh
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o space-invader.exe
.\space-invader.exe
```

Choose 1 for learning mode, 2 for normal mode, or 0 to exit. Use one command per line.

| Command | Action |
|---|---|
| a / d | Move one column left / right |
| f | Fire |
| af / df | Move and fire |
| Enter (empty line) | Wait one turn |
| i | Inspect live data structures |
| g | Show active enemies' BFS and DFS routes |
| s | Sort active and queued enemy IDs; trace searches |
| k | Predict the next queued enemy; enter its numeric ID |
| r | Pop the most recent recorded action for review (not undo) |
| p / n | Browse previous / next operation in doubly linked history |
| l | Display the current session's score tree |
| t | Show the highest-threat enemy and its column |
| h | Use one earned shield if health is below 3 |
| q | Return to the menu |

Inspection commands do not advance a turn. Invalid commands are rejected. The action review stack has a 20-item capacity; use r to free space. Each two successful hits earns a shield.

## Source files

| File | Purpose |
|---|---|
| main.cpp | Terminal menu, commands and input validation |
| game.h | Extended original Game class, rules and educational output |
| structures.h | Original ShotList, SpawnQueue and EnemyTable; read-only inspection added |
| learning_structures.h | Additional data structures for the learning features |
| algorithms.h | Searching and sorting algorithms |
| tests.cpp | Original checkpoint regression tests and new tests |
| TEST_RESULTS.txt | Actual test output |
| SAMPLE_RUN.txt | Actual terminal session |

## Data structures and algorithms

| Structure | Functional role | Source / adaptation |
|---|---|---|
| Record / struct | Shot and enemy coordinates, target priority | Checkpoint; target record added |
| Fixed array | Indexed 9 x 9 board and enemy ID grid | Checkpoint |
| Vector | Active enemy IDs; size/capacity display | Added |
| Singly linked list | Processed event sequence and internal BFS queue storage | Added |
| Circular singly linked list | ShotList owns bullets; traverse and remove spent shots | Checkpoint, based on course circular list |
| Doubly linked list | Browse actual operation history forward/backward | Added, following course next/prev approach |
| Stack | Review most recent action first | Adapted from notesheet ArrayStack; 20-item fixed array |
| Queue | SpawnQueue schedules enemies FIFO | Checkpoint, fixed circular array |
| Deque | Urgent hit/breach feedback before routine spawn feedback | Adapted from midterm circular array/growth approach; generic event type |
| Hash table / map | EnemyTable stores enemy records with ID as key and linked collision chains | Checkpoint |
| Binary search tree | Insert cumulative scores at completed waves; ordered traversal | Adapted from notesheet recursive BST; duplicate counter added |
| Heap / priority queue | Recommend closest-to-defense enemy | Added custom max heap |
| Graph | BFS selects next legal cell on original vertical routes; DFS inspection | Added adjacency lists |
| Set | Store unique achievement IDs | Added |
| Bag | Store and consume duplicate shield items | Added |

Linear search, recursive binary search and rotated sorted search follow the Midterm Forgiveness Program Q1. Insertion sort and the three searches are demonstrated using a copy of real game IDs (reversed before sorting and rotated after sorting for the exercise). Selection sort, merge sort and quick sort are independently implemented and tested. BFS is used during enemy descent; DFS shows reachable cells. The graph intentionally preserves straight-down movement from the checkpoint; it does not yet offer alternate routes.

### Complexity

- Array indexing: O(1); vector append amortized O(1), erase O(n).
- Circular shot append: O(1) with tail; traversal and removal pass O(b) for b shots.
- Queue enqueue/dequeue: O(1), fixed capacity 8; stack push/pop O(1), capacity 20.
- Deque end operations: amortized O(1), growth O(n); fixed mode rejects overflow.
- Linked list tail append and head pop O(1); history next/previous O(1).
- Hash: O(1 + chain length) per lookup; worst O(n), expected O(1) at bounded load. Five fixed buckets make collisions observable.
- BST: O(h) insert/search; O(n) traversal, where h is height (unbalanced worst O(n)).
- Heap: O(log n) push/pop and O(1) root access. Rebuilt after each turn.
- Graph BFS/DFS: O(V + E) time and O(V) auxiliary space; adjacency storage O(V + E).
- Linear search O(n); recursive binary search O(log n) time and stack space; rotated search O(n) worst case with duplicates, O(1) auxiliary space.
- Insertion/selection sort worst O(n^2); merge O(n log n), O(n) extra space; quick sort worst O(n^2), O(n) worst recursion space.

## Testing

```sh
c++ -std=c++17 -Wall -Wextra -pedantic tests.cpp -o space-invader-tests
./space-invader-tests
```

82 assertions passed in the Linux test environment. The original checkpoint tests are retained. They cover shots, queue wraparound/capacity, hash collisions, movement, scoring, wave advancement and game over. New checks cover list/history, fixed stack, deque growth, BST duplicates/search, heap order, graph reachability, set, bag and algorithms. AddressSanitizer and UndefinedBehaviorSanitizer also passed on the tested paths.

Quick demo: choose 1, enter k then 1 for the first FIFO question, enter f, then df four times, then press Enter ten times. (You can enter g and s after the first shot without advancing time.) The game reaches Wave 2, Score 30, Health 3, as in the original checkpoint. Enter l to inspect the BST and q to finish. The actual output is in SAMPLE_RUN.txt.

## Limitations and next steps

The interface is text only and updates per command, not continuously. The score tree stores wave scores within the current session, not persistent named player scores. The graph keeps the original vertical paths. The learning quiz currently covers FIFO; additional topic questions and learner testing would strengthen the educational tool. No claim of measured learning improvement is made. The complete course topic list has not been independently verified; cross-check with the instructor's modules before submitting.

## Code provenance and AI assistance
