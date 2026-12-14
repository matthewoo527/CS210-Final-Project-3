#include "game.h"
#include <cstdlib>
#include <iostream>

int passed = 0;
void check(bool pass, const char* message) {
    if (!pass) {
        cerr << "FAIL: " << message << '\n';
        exit(1);
    }
    ++passed;
}

// Original checkpoint regression tests (same assertions).
void testShots() {
    ShotList shots;
    shots.removeSpent();
    shots.insertEnd({1, -1});
    shots.insertEnd({2, 4});
    shots.insertEnd({3, -1});
    shots.removeSpent();
    ShotList::Node* first = shots.first();
    check(first != nullptr && first->data.x == 2, "head and tail removed");
    check(first->next == first, "remaining node closes the circle");
    first->data.y = -1;
    shots.removeSpent();
    check(shots.first() == nullptr, "last node removed");
    shots.insertEnd({4, -1});
    shots.insertEnd({5, -1});
    shots.removeSpent();
    check(shots.first() == nullptr, "all nodes removed");
    cout << "PASS shot list\n";
}

void testQueue() {
    SpawnQueue q;
    Enemy e{};
    check(!q.pop_front(e), "empty pop");
    for (int i = 0; i < q.capacity; ++i) {
        check(q.push_back({i,0,0}), "enqueue");
    }
    check(!q.push_back({99,0,0}), "full queue");
    check(q.pop_front(e) && e.id == 0, "first out");
    check(q.push_back({8,0,0}), "wrap around");
    for (int i = 1; i <= 8; ++i) {
        check(q.pop_front(e) && e.id == i, "FIFO order");
    }
    check(q.empty(), "drained queue");
    cout << "PASS spawn queue\n";
}

void testTable() {
    EnemyTable table;
    for (int id : {1,6,11}) {
        check(table.insert({id,3,0}), "insert colliding IDs");
    }
    check(!table.insert({6,8,2}), "duplicate ID");
    check(table.remove(6) && !table.find(6), "remove middle of chain");
    check(table.find(1) && table.find(11), "other keys survive");
    check(!table.remove(6), "missing ID");
    check(table.remove(11) && table.remove(1), "remove head and tail");
    cout << "PASS enemy table\n";
}

void testGame() {
    Game idle;
    for (int i = 0; i < 9; ++i) {
        idle.step(-1,false);
    }
    check(idle.board().back().front() == 'A', "left boundary");
    for (int i = 0; i < 10; ++i) {
        idle.step(1,false);
    }
    check(idle.board().back().back() == 'A', "right boundary");
    for (int i = 0; i < 60; ++i) {
        idle.step(0,false);
    }
    check(idle.over() && idle.health() == 0 && idle.score() == 0, "missed drones end game");
    check(!idle.won(), "defeat is not victory");
    auto ended = idle.board();
    idle.step(-1,true);
    check(idle.board() == ended, "game over freezes board");
    Game defense;
    defense.step(0, true);
    check(defense.board()[0][4] == 'D' && defense.board()[7][4] == '|',
          "first spawn and first shot");
    for (int i = 0; i < 4; i++) {
        defense.step(1, true);
    }
    for (int i = 0; i < 10; i++) {
        defense.step(0, false);
    }
    check(defense.score() == 30 && defense.health() == 3 && defense.wave() == 2,
          "three hits clear wave and award 30 points");
    cout << "PASS gameplay (original checkpoint sequence)\n";
}

void testVictory() {
    Game game;
    int player = Game::width / 2;
    int direction = 1;
    check(!game.over() && game.wavesCompleted() == 0, "new game is active");

    // Sweep across the board while firing, until victory or defeat.
    for (int i = 0; i < 250 && !game.over(); ++i) {
        if (player == Game::width - 1) {
            direction = -1;
        }
        if (player == 0) {
            direction = 1;
        }
        player += direction;
        game.step(direction, true);
    }
    check(game.won() && game.over(), "five waves end in victory");
    check(game.wave() == Game::maxWaves, "no sixth wave");
    check(game.wavesCompleted() == Game::maxWaves, "all waves completed");
    check(game.score() == 250 && game.health() == 3, "all 25 enemies hit");

    auto ended = game.board();
    int turns = game.turns();
    game.step(-1, true);
    check(game.board() == ended && game.turns() == turns && game.score() == 250,
          "victory freezes gameplay");
    Game replay;
    check(!replay.over() && replay.wave() == 1 && replay.score() == 0,
          "new game resets after victory");
    cout << "PASS five-wave victory and replay\n";
}

void testLearningStructures() {
    LinkedList<int> list;
    list.pushBack(1);
    list.pushBack(2);
    check(list.popFront() == 1 && list.popFront() == 2 && list.empty(), "regular list");
    History history;
    history.add("first");
    history.add("second");
    check(history.previous() == "first" && history.next() == "second", "doubly linked history");
    Stack<int> stack;
    for (int i = 0; i < 20; i++) {
        check(stack.push(i), "stack push");
    }
    check(!stack.push(20), "stack full");
    check(stack.pop() == 19 && stack.pop() == 18, "LIFO");
    ArrayDeque<int> deque(2);
    deque.push_back(1);
    deque.push_front(2);
    deque.push_back(3);
    check(deque.capacity() == 4, "deque grows");
    check(deque.pop_front() == 2 && deque.pop_back() == 3 && deque.pop_front() == 1, "both deque ends");
    ArrayDeque<int> fixed(1, true);
    check(fixed.push_back(1) && !fixed.push_front(2), "fixed deque rejects overflow");
    ScoreTree tree;
    for (int x : {20, 10, 30, 20}) {
        tree.insert(x);
    }
    check(tree.values() == vector<int>({10,20,20,30}), "BST inorder and duplicates");
    check(tree.contains(10) && !tree.contains(99), "recursive BST search");
    MaxHeap heap;
    heap.push({1,2});
    heap.push({2,9});
    heap.push({3,5});
    check(heap.pop().id == 2 && heap.pop().id == 3 && heap.pop().id == 1, "heap priority");
    Graph graph(4);
    graph.addEdge(0,1);
    graph.addEdge(1,2);
    check(graph.bfs(0,2) == vector<int>({0,1,2}), "BFS path");
    check(graph.bfs(0,3).empty(), "unreachable graph vertex");
    check(graph.dfs(0) == vector<int>({0,1,2}), "DFS order");
    IntSet set;
    check(set.add(1) && !set.add(1) && set.contains(1), "unique set");
    Bag bag;
    bag.add("shield");
    bag.add("shield");
    check(bag.removeOne("shield") && bag.values().size() == 1, "bag duplicates");
    cout << "PASS learning structures\n";
}

void testAlgorithms() {
    vector<int> original{7,3,5,3,9,1};
    vector<int> sorted{1,3,3,5,7,9};
    check(linearSearch(original, 5) == 2 && linearSearch(original, 2) == -1, "linear search");
    check(binarySearch(sorted, 7) == 4 && binarySearch(sorted, 2) == -1, "recursive binary search");
    check(rotatedSearch({15,18,2,3,6,12}, 3) == 3, "rotated search");
    check(rotatedSearch({2,2,2,2}, 3) == -1, "rotated duplicates");
    vector<int> a = original;
    insertionSort(a);
    check(a == sorted, "insertion sort");
    a = original;
    selectionSort(a);
    check(a == sorted, "selection sort");
    a = original;
    mergeSort(a);
    check(a == sorted, "merge sort");
    a = original;
    quickSort(a);
    check(a == sorted, "quick sort");
    cout << "PASS algorithms\n";
}

int main() {
    testShots();
    testQueue();
    testTable();
    testGame();
    testVictory();
    testLearningStructures();
    testAlgorithms();
    cout << "ALL " << passed << " assertions passed\n";
}
