# Source Code
## main.cpp
```cpp
#include "game.h"
#include <iostream>
#include <string>

int main() {
    cout << "SPACE INVADER: DATA STRUCTURE LEARNING LAB\n";
    cout << "1. Learning mode\n2. Normal mode\n0. Exit\nChoice: ";
    string input;
    while (getline(cin, input) && input != "0") {
        if (input != "1" && input != "2") {
            cout << "Choose 1, 2 or 0: ";
            continue;
        }
        bool learning = input == "1";
        Game game;
        cout << "Survive all " << Game::maxWaves << " waves to win.\n";
        cout << "A = ship, D = invader, | = shot\n";
        cout << "a/d move, f fire, af/df move + fire, Enter wait, q quit.\n";
        cout << "i inspect, g graph, s sort/search, k quiz, r stack review,\n";
        cout << "p/n history, l scores, t target hint, h shield.\n";
        while (true) {
            game.display(learning);
            if (game.over()) {
                if (game.won()) {
                    cout << "YOU WIN! All five waves completed.\n";
                } else {
                    cout << "GAME OVER! No health remaining.\n";
                }
                break;
            }
            cout << "> ";
            if (!getline(cin, input) || input == "q") {
                break;
            }
            if (input == "i") {
                game.display(true);
            } else if (input == "g") {
                game.inspectGraph();
            } else if (input == "s") {
                game.sortSearch();
            } else if (input == "k") {
                game.quiz(cin);
            } else if (input == "r") {
                game.reviewAction();
            } else if (input == "p") {
                game.previous();
            } else if (input == "n") {
                game.next();
            } else if (input == "l") {
                game.showScores();
            } else if (input == "t") {
                game.aim();
            } else if (input == "h") {
                game.useShield();
            } else if (input == "" || input == "f" || input == "a" || input == "d"
                       || input == "af" || input == "df") {
                int move = 0;
                if (input.find('a') != string::npos) {
                    move = -1;
                }
                if (input.find('d') != string::npos) {
                    move = 1;
                }
                game.step(move, input.find('f') != string::npos);
            } else {
                cout << "Invalid command. No turn advanced.\n";
            }
        }
        game.summary();
        cout << "\n1. Learning mode\n2. Normal mode\n0. Exit\nChoice: ";
    }
    return 0;
}
```

## game.h
```cpp
#pragma once
#include "structures.h"
#include "learning_structures.h"
#include "algorithms.h"
#include <array>

// Final extension of the original checkpoint Game class.
class Game {
public:
    static constexpr int width = 9;
    static constexpr int height = 9;
    static constexpr int maxWaves = 5;
    using Board = std::array<std::array<char, width>, height>;

private:
    ShotList shots;
    SpawnQueue waiting;
    EnemyTable enemies;
    std::array<std::array<int, width>, height> grid{};
    int player = width / 2;
    int points = 0;
    int shields = 3;
    int waveNumber = 0;
    int completedWaves = 0;
    int tick = 0;
    int totalTurns = 0;
    int active = 0;
    int nextId = 1;

    // New learning features; original containers still own game state.
    vector<int> activeIds;
    History history;
    Stack<string> actions;
    ArrayDeque<string> events{2};
    LinkedList<string> processed;
    ScoreTree scores;
    MaxHeap threats;
    Graph routes{width * height};
    IntSet achievements;
    Bag inventory;
    vector<string> latest;
    int answered = 0;
    int correct = 0;

    void note(string message) {
        latest.push_back(message);
        history.add(message);
    }

    void startWave() {
        ++waveNumber;
        tick = 0;
        int count = std::min(2 + waveNumber, SpawnQueue::capacity);
        for (int i = 0; i < count; ++i) {
            Enemy enemy{nextId++, (4 + i * 2 + waveNumber - 1) % width, 0};
            waiting.push_back(enemy);
            note("Queue push_back E" + to_string(enemy.id) + " : O(1)");
        }
    }

    void removeEnemy(int id) {
        enemies.remove(id);
        int index = linearSearch(activeIds, id);
        if (index != -1) {
            activeIds.erase(activeIds.begin() + index);
        }
        --active;
        note("Hash remove E" + to_string(id) + "; vector erase O(n)");
    }

    // Used by both movement and the graph explorer.
    vector<int> enemyPath(const Enemy& enemy) const {
        int start = enemy.y * width + enemy.x;
        int goal = (height - 1) * width + enemy.x;
        return routes.bfs(start, goal);
    }

    void descend() {
        // Keep the original bottom-first movement and timing.
        for (int y = height - 2; y >= 0; --y) {
            for (int x = 0; x < width; ++x) {
                int id = grid[y][x];
                if (!id) {
                    continue;
                }
                Enemy* enemy = enemies.find(id);
                vector<int> path = enemyPath(*enemy);
                if (path.size() < 2) {
                    continue;
                }
                grid[y][x] = 0;
                enemy->y = path[1] / width;
                if (enemy->y == height - 1) {
                    removeEnemy(id);
                    shields = std::max(0, shields - 1);
                    events.push_front("Breach E" + to_string(id));
                } else {
                    grid[enemy->y][x] = id;
                }
                note("Graph BFS selected next row for E" + to_string(id));
            }
        }
    }

    void checkShots(bool moveUp) {
        ShotList::Node* first = shots.first();
        if (first == nullptr) {
            return;
        }
        ShotList::Node* current = first;
        do {
            Shot& shot = current->data;
            if (moveUp) {
                shot.y--;
            }
            if (shot.y >= 0 && hit(shot)) {
                shot.y = -1;
            }
            if (shot.y < 0) {
                note("Circular list: remove spent shot during traversal O(b)");
            }
            current = current->next;
        } while (current != first);
        shots.removeSpent();
    }

    bool hit(Shot shot) {
        int& id = grid[shot.y][shot.x];
        if (!id || enemies.find(id) == nullptr) {
            return false;
        }
        int target = id;
        removeEnemy(target);
        id = 0;
        points += 10;
        events.push_front("Hit E" + to_string(target));
        if (achievements.add(1)) {
            note("Set: first hit achievement added");
        }
        if (points % 20 == 0) {
            inventory.add("shield");
            note("Bag: earned one shield; duplicates allowed");
        }
        return true;
    }

    void refreshHeap() {
        threats.clear();
        for (int id : activeIds) {
            const Enemy* enemy = enemies.find(id);
            if (enemy != nullptr) {
                threats.push({id, enemy->y});
            }
        }
    }

    void processEvents() {
        // The deque prioritizes urgent hits/breaches ahead of routine spawns.
        // The ordinary linked list keeps the most recent processed events.
        while (!processed.empty()) {
            processed.popFront();
        }
        while (!events.empty()) {
            string event = events.pop_front();
            processed.pushBack(event);
            note("Deque pop_front: " + event);
        }
    }

    template <class T> void printValues(const vector<T>& values) const {
        if (values.empty()) {
            cout << "(empty)";
        }
        for (const T& value : values) {
            cout << value << ' ';
        }
        cout << '\n';
    }

public:
    Game() {
        // Each column is a directed path of adjacent board cells.
        // BFS controls the next legal move; original enemies still go down.
        for (int y = 0; y < height - 1; y++) {
            for (int x = 0; x < width; x++) {
                routes.addEdge(y * width + x, (y + 1) * width + x);
            }
        }
        startWave();
    }

    int score() const {
        return points;
    }
    int health() const {
        return shields;
    }
    int wave() const {
        return waveNumber;
    }
    int turns() const {
        return totalTurns;
    }
    int wavesCompleted() const {
        return completedWaves;
    }
    bool won() const {
        return completedWaves == maxWaves;
    }
    bool over() const {
        return shields == 0 || won();
    }

    void step(int direction, bool fire) {
        if (over()) {
            return;
        }
        latest.clear();
        ++totalTurns;
        if (direction < 0 && player > 0) {
            player--;
        }
        if (direction > 0 && player < width - 1) {
            player++;
        }
        string action = "wait";
        if (direction < 0) {
            action = "left";
        }
        if (direction > 0) {
            action = "right";
        }
        if (fire) {
            action += "+fire";
            shots.insertEnd({player, height - 1});
            note("Circular list insertEnd: O(1) with tail");
        }
        if (!actions.push(action)) {
            note("ArrayStack is full (20 actions); review with r to free space");
        }
        if (tick % 3 == 0) {
            Enemy e{};
            if (waiting.pop_front(e)) {
                enemies.insert(e);
                grid[e.y][e.x] = e.id;
                ++active;
                activeIds.push_back(e.id);
                events.push_back("Spawn E" + to_string(e.id));
                note("Queue pop_front E" + to_string(e.id) + " : O(1)");
                note("Hash insert E" + to_string(e.id) + "; vector append amortized O(1)");
            }
        }
        checkShots(true);
        if (++tick % 4 == 0) {
            descend();
            checkShots(false);
        }
        processEvents();
        refreshHeap();
        if (!over() && waiting.empty() && active == 0) {
            scores.insert(points);
            achievements.add(waveNumber + 1);
            note("BST insert completed wave score " + to_string(points) + " : O(h)");
            ++completedWaves;
            if (!won()) {
                startWave();
            } else {
                note("All five waves completed!");
            }
        }
    }

    Board board() const {
        Board cells{};
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                cells[y][x] = grid[y][x] ? 'D' : '.';
            }
        }
        const ShotList::Node* first = shots.first();
        if (first != nullptr) {
            const ShotList::Node* current = first;
            do {
                Shot shot = current->data;
                cells[shot.y][shot.x] = '|';
                current = current->next;
            } while (current != first);
        }
        cells[height - 1][player] = 'A';
        return cells;
    }

    void display(bool learning) const {
        cout << "\nWave " << wave() << '/' << maxWaves << "   Score " << score()
             << "   Health " << health() << "   Turn " << turns() << '\n';
        for (const auto& row : board()) {
            for (char cell : row) {
                cout << cell << ' ';
            }
            cout << '\n';
        }
        if (!learning) {
            return;
        }
        cout << "\n--- LIVE DATA STRUCTURES ---\n";
        cout << "Array: 9 x 9 grid\nVector: size=" << activeIds.size()
             << " capacity=" << activeIds.capacity() << " IDs: ";
        printValues(activeIds);
        cout << "Circular shot list: ";
        shots.display();
        cout << "Queue: ";
        waiting.display();
        cout << "Stack (top on right): ";
        printValues(actions.values());
        cout << "Heap (id:priority): ";
        for (Target t : threats.values()) {
            cout << 'E' << t.id << ':' << t.priority << ' ';
        }
        cout << "\nDeque after processing: size=" << events.size() << '\n';
        cout << "Singly linked processed events: ";
        printValues(processed.values());
        cout << "BST inorder wave scores: ";
        printValues(scores.values());
        cout << "Set achievements: ";
        printValues(achievements.values());
        cout << "Bag inventory: ";
        printValues(inventory.values());
        cout << "Doubly linked history selection: " << history.selected() << '\n';
        cout << "Hash buckets (ID % 5):\n";
        enemies.display();
        cout << "Latest operations:\n";
        for (const string& message : latest) {
            cout << "  " << message << '\n';
        }
    }

    void inspectGraph() const {
        for (int id : activeIds) {
            const Enemy* e = enemies.find(id);
            cout << "E" << id << " BFS path (cell indices): ";
            printValues(enemyPath(*e));
            cout << "DFS visit order: ";
            printValues(routes.dfs(e->y * width + e->x));
        }
        if (activeIds.empty()) {
            cout << "No active enemies.\n";
        }
    }

    void sortSearch() const {
        vector<int> numbers = activeIds;
        vector<int> queued = waiting.ids();
        numbers.insert(numbers.end(), queued.begin(), queued.end());
        reverse(numbers.begin(), numbers.end());
        cout << "Enemy IDs before sort: ";
        printValues(numbers);
        if (numbers.empty()) {
            return;
        }
        int key = numbers.back();
        cout << "Linear search index of E" << key << ": " << linearSearch(numbers, key) << '\n';
        insertionSort(numbers, true);
        cout << "After insertion sort: ";
        printValues(numbers);
        int found = binarySearch(numbers, key, true);
        cout << "Recursive binary search index: " << found << '\n';
        if (numbers.size() > 1) {
            rotate(numbers.begin(), numbers.begin() + 1, numbers.end());
        }
        cout << "Rotated IDs: ";
        printValues(numbers);
        cout << "Rotated search index: " << rotatedSearch(numbers, key) << '\n';
    }

    void quiz(istream& input) {
        vector<int> ids = waiting.ids();
        if (ids.empty()) {
            cout << "Queue empty; wait for next wave before this quiz.\n";
            return;
        }
        waiting.display();
        cout << "Which enemy ID will dequeue next? ";
        string answer;
        if (!getline(input, answer)) {
            return;
        }
        ++answered;
        if (answer == to_string(ids.front())) {
            ++correct;
            cout << "Correct! FIFO removes the front first.\n";
        } else {
            cout << "Answer: E" << ids.front() << ". FIFO removes the front first.\n";
        }
    }

    void reviewAction() {
        if (actions.empty()) {
            cout << "Stack empty.\n";
            return;
        }
        cout << "LIFO pop: " << actions.pop() << " (review only, not undo)\n";
    }
    void previous() {
        cout << "History: " << history.previous() << '\n';
    }
    void next() {
        cout << "History: " << history.next() << '\n';
    }
    void showScores() const {
        scores.display();
    }
    void aim() {
        if (threats.empty()) {
            cout << "No target.\n";
            return;
        }
        const Enemy* enemy = enemies.find(threats.top().id);
        cout << "Heap root recommends E" << enemy->id << " at column " << enemy->x << '\n';
    }
    void useShield() {
        if (over()) {
            return;
        }
        if (shields >= 3 || !inventory.removeOne("shield")) {
            cout << "No usable shield (health full or inventory empty).\n";
            return;
        }
        ++shields;
        note("Bag removeOne shield");
    }
    void summary() const {
        cout << "Final score: " << points << " | waves completed: "
             << completedWaves << '/' << maxWaves << " | health: " << shields << '\n';
        cout << "Learning quiz: " << correct << '/' << answered << " correct\n";
    }
};
```

## structures.h
```cpp
#pragma once
#include <iostream>
#include <vector>

// From Final Project 2: circular singly linked list.
struct Shot {
    int x;
    int y;
};

class ShotList {
public:
    struct Node {
        Shot data;
        Node* next;
    };

private:
    Node* head = nullptr;
    Node* tail = nullptr;

public:
    ShotList() = default;
    ShotList(const ShotList&) = delete;
    ShotList& operator=(const ShotList&) = delete;

    ~ShotList() {
        while (head != nullptr) {
            deleteAfter(tail);
        }
    }

    void insertEnd(Shot shot) {
        Node* node = new Node{shot, nullptr};
        if (head == nullptr) {
            head = node;
        } else {
            tail->next = node;
        }
        tail = node;
        tail->next = head;
    }

    Node* first() {
        return head;
    }

    const Node* first() const {
        return head;
    }

    void removeSpent() {
        if (head == nullptr) {
            return;
        }
        Node* previous = tail;
        bool checkedLast = false;
        while (!checkedLast) {
            Node* current = previous->next;
            checkedLast = current == tail;
            if (current->data.y < 0) {
                deleteAfter(previous);
            } else {
                previous = current;
            }
        }
    }

    // Final extension: display the actual circular links, not a copied example.
    void display() const {
        std::cout << "HEAD -> ";
        if (head == nullptr) {
            std::cout << "empty\n";
            return;
        }
        const Node* current = head;
        do {
            std::cout << '(' << current->data.x << ',' << current->data.y << ") -> ";
            current = current->next;
        } while (current != head);
        std::cout << "HEAD\n";
    }

private:
    void deleteAfter(Node* previous) {
        Node* current = previous->next;
        if (head == tail) {
            head = nullptr;
            tail = nullptr;
        } else {
            previous->next = current->next;
            if (current == head) {
                head = current->next;
            }
            if (current == tail) {
                tail = previous;
            }
        }
        delete current;
    }
};

struct Enemy {
    int id;
    int x;
    int y;
};

// From Final Project 2: fixed-capacity circular-array FIFO.
class SpawnQueue {
public:
    static constexpr int capacity = 8;

private:
    Enemy items[capacity]{};
    int front = 0;
    int count = 0;

    int index(int position) const {
        return (front + position) % capacity;
    }

public:
    bool empty() const {
        return count == 0;
    }

    bool push_back(Enemy enemy) {
        if (count == capacity) {
            return false;
        }
        items[index(count)] = enemy;
        count++;
        return true;
    }

    bool pop_front(Enemy& enemy) {
        if (empty()) {
            return false;
        }
        enemy = items[front];
        front = index(1);
        count--;
        return true;
    }

    // Final extension: read-only inspection for the learning dashboard.
    std::vector<int> ids() const {
        std::vector<int> result;
        for (int i = 0; i < count; i++) {
            result.push_back(items[index(i)].id);
        }
        return result;
    }

    void display() const {
        std::cout << "front=" << front << " count=" << count << " capacity=" << capacity << " | FRONT ";
        for (int i = 0; i < count; i++) {
            std::cout << 'E' << items[index(i)].id << ' ';
        }
        std::cout << "REAR\n";
    }
};

// From Final Project 2: five linked hash buckets.
class EnemyTable {
private:
    struct Node {
        Enemy data;
        Node* next;
    };
    static constexpr int bucketCount = 5;
    Node* buckets[bucketCount]{};

    int hash(int id) const {
        int index = id % bucketCount;
        if (index < 0) {
            index += bucketCount;
        }
        return index;
    }

public:
    EnemyTable() = default;
    EnemyTable(const EnemyTable&) = delete;
    EnemyTable& operator=(const EnemyTable&) = delete;

    ~EnemyTable() {
        for (int i = 0; i < bucketCount; i++) {
            while (buckets[i] != nullptr) {
                Node* current = buckets[i];
                buckets[i] = current->next;
                delete current;
            }
        }
    }

    const Enemy* find(int id) const {
        const Node* current = buckets[hash(id)];
        while (current != nullptr) {
            if (current->data.id == id) {
                return &current->data;
            }
            current = current->next;
        }
        return nullptr;
    }

    Enemy* find(int id) {
        Node* current = buckets[hash(id)];
        while (current != nullptr) {
            if (current->data.id == id) {
                return &current->data;
            }
            current = current->next;
        }
        return nullptr;
    }

    bool insert(Enemy enemy) {
        if (find(enemy.id) != nullptr) {
            return false;
        }
        int index = hash(enemy.id);
        buckets[index] = new Node{enemy, buckets[index]};
        return true;
    }

    bool remove(int id) {
        int index = hash(id);
        Node* current = buckets[index];
        Node* previous = nullptr;
        while (current != nullptr && current->data.id != id) {
            previous = current;
            current = current->next;
        }
        if (current == nullptr) {
            return false;
        }
        if (previous == nullptr) {
            buckets[index] = current->next;
        } else {
            previous->next = current->next;
        }
        delete current;
        return true;
    }

    void display() const {
        for (int i = 0; i < bucketCount; i++) {
            std::cout << "  [" << i << "] -> ";
            const Node* current = buckets[i];
            while (current != nullptr) {
                std::cout << 'E' << current->data.id << " -> ";
                current = current->next;
            }
            std::cout << "NULL\n";
        }
    }
};
```

## algorithms.h
```cpp
#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <vector>
#include <iostream>
#include <algorithm>
using namespace std;

// Search each element from left to right. Return -1 if not found.
inline int linearSearch(const vector<int>& numbers, int key) {
    for (int i = 0; i < static_cast<int>(numbers.size()); i++) {
        if (numbers[i] == key) {
            return i;
        }
    }
    return -1;
}

// Binary search requires a sorted vector.
// Adapted from Question 1(b), Midterm Forgiveness Program.
inline int binarySearchRecursive(const vector<int>& numbers, int low, int high,
                                 int key, bool trace = false) {
    if (low > high) {
        return -1;
    }
    int mid = low + (high - low) / 2;
    if (trace) {
        cout << "  compare index " << mid << " (" << numbers[mid] << ")\n";
    }
    if (numbers[mid] == key) {
        return mid;
    }
    if (numbers[mid] < key) {
        return binarySearchRecursive(numbers, mid + 1, high, key, trace);
    }
    return binarySearchRecursive(numbers, low, mid - 1, key, trace);
}

inline int binarySearch(const vector<int>& numbers, int key, bool trace = false) {
    int high = static_cast<int>(numbers.size()) - 1;
    return binarySearchRecursive(numbers, 0, high, key, trace);
}

// Adapted from Question 1(d), including duplicate handling.
inline int rotatedSearch(const vector<int>& numbers, int key) {
    int low = 0;
    int high = static_cast<int>(numbers.size()) - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (numbers[mid] == key) {
            return mid;
        }
        if (numbers[low] == numbers[mid] && numbers[mid] == numbers[high]) {
            low++;
            high--;
        } else if (numbers[low] <= numbers[mid]) {
            if (numbers[low] <= key && key < numbers[mid]) {
                high = mid - 1;
            } else {
                low = mid + 1;
            }
        } else {
            if (numbers[mid] < key && key <= numbers[high]) {
                low = mid + 1;
            } else {
                high = mid - 1;
            }
        }
    }
    return -1;
}

// Take one element and insert it into the sorted left portion.
inline void insertionSort(vector<int>& numbers, bool trace = false) {
    for (int i = 1; i < static_cast<int>(numbers.size()); i++) {
        int key = numbers[i];
        int j = i - 1;

        while (j >= 0 && numbers[j] > key) {
            if (trace) {
                cout << "  shift " << numbers[j] << " right\n";
            }
            numbers[j + 1] = numbers[j];
            j--;
        }
        numbers[j + 1] = key;
        if (trace) {
            cout << "  insert " << key << " at index " << j + 1 << "\n";
        }
    }
}

// Find the smallest remaining value and move it to the front.
inline void selectionSort(vector<int>& numbers) {
    for (int i = 0; i < static_cast<int>(numbers.size()); i++) {
        int minIndex = i;
        for (int j = i + 1; j < static_cast<int>(numbers.size()); j++) {
            if (numbers[j] < numbers[minIndex]) {
                minIndex = j;
            }
        }
        swap(numbers[i], numbers[minIndex]);
    }
}

// Split the vector in half, sort each half, then merge.
inline void mergeSort(vector<int>& numbers) {
    if (numbers.size() < 2) {
        return;
    }

    size_t mid = numbers.size() / 2;
    vector<int> left(numbers.begin(), numbers.begin() + mid);
    vector<int> right(numbers.begin() + mid, numbers.end());

    mergeSort(left);
    mergeSort(right);

    size_t i = 0;
    size_t j = 0;
    size_t k = 0;

    while (i < left.size() && j < right.size()) {
        if (left[i] <= right[j]) {
            numbers[k] = left[i];
            i++;
        } else {
            numbers[k] = right[j];
            j++;
        }
        k++;
    }
    while (i < left.size()) {
        numbers[k] = left[i];
        i++;
        k++;
    }
    while (j < right.size()) {
        numbers[k] = right[j];
        j++;
        k++;
    }
}

// Partition around the last element, then sort both sides.
inline void quickRange(vector<int>& numbers, int low, int high) {
    if (low >= high) {
        return;
    }

    int pivot = numbers[high];
    int i = low;
    for (int j = low; j < high; j++) {
        if (numbers[j] <= pivot) {
            swap(numbers[i], numbers[j]);
            i++;
        }
    }
    swap(numbers[i], numbers[high]);
    quickRange(numbers, low, i - 1);
    quickRange(numbers, i + 1, high);
}

inline void quickSort(vector<int>& numbers) {
    quickRange(numbers, 0, static_cast<int>(numbers.size()) - 1);
}
#endif
```

## learning_structures.h
```cpp
#ifndef LEARNING_STRUCTURES_H
#define LEARNING_STRUCTURES_H
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <stdexcept>
using namespace std;

// Simple, class-style implementations. STL vectors provide storage, not the algorithms.
// Singly linked list: processed events and storage for the BFS queue.
template <class T> class LinkedList {
    struct Node {
        T data;
        Node* next;

        Node(T x) : data(x), next(nullptr) {}
    };

    Node* head = nullptr;
    Node* tail = nullptr;

public:
    LinkedList() = default;
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    ~LinkedList() {
        while (head) {
            popFront();
        }
    }

    bool empty() const {
        return head == nullptr;
    }

    void pushBack(T value) {
        Node* node = new Node(value);
        if (tail) {
            tail->next = node;
        } else {
            head = node;
        }
        tail = node;
    }

    T popFront() {
        if (empty()) {
            throw underflow_error("empty list");
        }
        Node* node = head;
        T value = node->data;
        head = head->next;
        if (!head) {
            tail = nullptr;
        }
        delete node;
        return value;
    }

    vector<T> values() const {
        vector<T> result;
        for (Node* node = head; node; node = node->next) {
            result.push_back(node->data);
        }
        return result;
    }
};

// Linked-list FIFO queue: used for BFS; SpawnQueue handles enemy spawning.
template <class T> class Queue {
    LinkedList<T> list;

public:
    bool empty() const {
        return list.empty();
    }

    void enqueue(T x) {
        list.pushBack(x);
    }

    T dequeue() {
        return list.popFront();
    }
};

// LIFO stack: review the most recent action first.
// Adapted from the notesheet ArrayStack: top index and fixed array.
template <class T> class Stack {
    T items[20]{};
    int top = -1;

public:
    bool empty() const {
        return top == -1;
    }

    bool push(T x) {
        if (top == 19) {
            return false;
        }
        top++;
        items[top] = x;
        return true;
    }

    T pop() {
        if (empty()) {
            throw underflow_error("empty stack");
        }
        T x = items[top];
        top--;
        return x;
    }

    vector<T> values() const {
        vector<T> result;
        for (int i = 0; i <= top; i++) {
            result.push_back(items[i]);
        }
        return result;
    }
};

// Circular array deque: grow by copying in logical order when full.
template <class T> class ArrayDeque {
    vector<T> items;
    size_t front = 0;
    size_t count = 0;
    bool fixedCapacity;

    bool makeRoom() {
        if (count < items.size()) {
            return true;
        }
        if (fixedCapacity) {
            return false;
        }
        vector<T> bigger(items.size() * 2);
        for (size_t i = 0; i < count; ++i) {
            bigger[i] = items[(front + i) % items.size()];
        }
        items.swap(bigger);
        front = 0;
        return true;
    }

public:
    explicit ArrayDeque(size_t capacity = 4, bool fixedCapacity = false)
        : items(max(size_t(1), capacity)), fixedCapacity(fixedCapacity) {}

    bool empty() const {
        return count == 0;
    }

    size_t size() const {
        return count;
    }

    size_t capacity() const {
        return items.size();
    }

    bool push_front(T x) {
        if (!makeRoom()) {
            return false;
        }
        front = (front + items.size() - 1) % items.size();
        items[front] = x;
        ++count;
        return true;
    }

    bool push_back(T x) {
        if (!makeRoom()) {
            return false;
        }
        items[(front + count) % items.size()] = x;
        ++count;
        return true;
    }

    T pop_front() {
        if (empty()) {
            throw underflow_error("empty deque");
        }
        T x = items[front];
        front = (front + 1) % items.size();
        --count;
        return x;
    }

    T pop_back() {
        if (empty()) {
            throw underflow_error("empty deque");
        }
        T x = items[(front + count - 1) % items.size()];
        --count;
        return x;
    }

    vector<T> values() const {
        vector<T> v;
        for (size_t i = 0; i < count; ++i) {
            v.push_back(items[(front + i) % items.size()]);
        }
        return v;
    }
};

// Doubly linked list for browsing operation history.
class History {
    struct Node {
        string data;
        Node* prev = nullptr;
        Node* next = nullptr;

        Node(string x) : data(x) {}
    };

    Node* head = nullptr;
    Node* tail = nullptr;
    Node* current = nullptr;

public:
    History() = default;
    History(const History&) = delete;
    History& operator=(const History&) = delete;

    ~History() {
        while (head) {
            Node* n = head;
            head = head->next;
            delete n;
        }
    }

    void add(string x) {
        Node* n = new Node(x);
        n->prev = tail;
        if (tail) {
            tail->next = n;
        } else {
            head = n;
        }
        tail = n;
        current = n;
    }

    string previous() {
        if (current && current->prev) {
            current = current->prev;
        }
        return selected();
    }

    string next() {
        if (current && current->next) {
            current = current->next;
        }
        return selected();
    }

    string selected() const {
        if (current == nullptr) {
            return "(empty)";
        }
        return current->data;
    }
};

// Binary search tree: store round scores in sorted order.
class ScoreTree {
    struct Node {
        int score;
        int count = 1;
        Node* left = nullptr;
        Node* right = nullptr;

        Node(int x) : score(x) {}
    };

    Node* root = nullptr;

    void clear(Node* n) {
        if (!n) {
            return;
        }
        clear(n->left);
        clear(n->right);
        delete n;
    }

    void inorder(Node* n, vector<int>& v) const {
        if (!n) {
            return;
        }
        inorder(n->left, v);
        for (int i = 0; i < n->count; ++i) {
            v.push_back(n->score);
        }
        inorder(n->right, v);
    }

    void print(Node* n, int depth) const {
        if (!n) {
            return;
        }
        print(n->right, depth + 1);
        cout << string(depth * 4, ' ') << n->score << " (x" << n->count << ")\n";
        print(n->left, depth + 1);
    }

public:
    ScoreTree() = default;
    ScoreTree(const ScoreTree&) = delete;
    ScoreTree& operator=(const ScoreTree&) = delete;

    ~ScoreTree() {
        clear(root);
    }

private:
    // Adapted from the notesheet BinarySearchTree recursive insertion/search.
    Node* insert(Node* node, int x) {
        if (node == nullptr) {
            return new Node(x);
        }
        if (x < node->score) {
            node->left = insert(node->left, x);
        } else if (x > node->score) {
            node->right = insert(node->right, x);
        } else {
            node->count++;
        }
        return node;
    }

    bool search(Node* node, int x) const {
        if (node == nullptr) {
            return false;
        }
        if (node->score == x) {
            return true;
        }
        if (x < node->score) {
            return search(node->left, x);
        }
        return search(node->right, x);
    }

public:
    void insert(int x) {
        root = insert(root, x);
    }

    bool contains(int x) const {
        return search(root, x);
    }

    vector<int> values() const {
        vector<int> v;
        inorder(root, v);
        return v;
    }

    void display() const {
        if (!root) {
            cout << "(empty)\n";
        } else {
            print(root, 0);
        }
    }
};

struct Target {
    int id = 0;
    int priority = 0;
};

// Max heap: the highest-priority enemy stays at the root.
class MaxHeap {
    vector<Target> items;

    bool higher(Target first, Target second) const {
        return first.priority > second.priority ||
               (first.priority == second.priority && first.id < second.id);
    }

public:
    bool empty() const {
        return items.empty();
    }

    void clear() {
        items.clear();
    }

    void push(Target target) {
        items.push_back(target);
        size_t index = items.size() - 1;
        while (index > 0) {
            size_t parent = (index - 1) / 2;
            if (!higher(items[index], items[parent])) {
                break;
            }
            swap(items[index], items[parent]);
            index = parent;
        }
    }

    Target top() const {
        if (empty()) {
            throw underflow_error("empty heap");
        }
        return items[0];
    }

    Target pop() {
        Target target = top();
        items[0] = items.back();
        items.pop_back();
        size_t index = 0;
        while (index < items.size()) {
            size_t largest = index;
            size_t left = 2 * index + 1;
            size_t right = left + 1;
            if (left < items.size() && higher(items[left], items[largest])) {
                largest = left;
            }
            if (right < items.size() && higher(items[right], items[largest])) {
                largest = right;
            }
            if (largest == index) {
                break;
            }
            swap(items[index], items[largest]);
            index = largest;
        }
        return target;
    }

    const vector<Target>& values() const {
        return items;
    }
};

// Adjacency-list graph: possible moves between board cells.
class Graph {
    vector<vector<int>> adjacency;

    void dfsVisit(int vertex, vector<bool>& visited, vector<int>& order) const {
        visited[vertex] = true;
        order.push_back(vertex);
        for (int neighbor : adjacency[vertex]) {
            if (!visited[neighbor]) {
                dfsVisit(neighbor, visited, order);
            }
        }
    }

public:
    explicit Graph(int vertexCount) : adjacency(vertexCount) {}

    void addEdge(int from, int to) {
        adjacency.at(from).push_back(to);
    }

    vector<int> bfs(int start, int goal) const {
        vector<int> parent(adjacency.size(), -1);
        Queue<int> queue;
        parent.at(start) = start;
        queue.enqueue(start);
        while (!queue.empty()) {
            int vertex = queue.dequeue();
            if (vertex == goal) {
                break;
            }
            for (int neighbor : adjacency[vertex]) {
                if (parent[neighbor] == -1) {
                    parent[neighbor] = vertex;
                    queue.enqueue(neighbor);
                }
            }
        }
        if (parent.at(goal) == -1) {
            return {};
        }
        vector<int> path;
        for (int vertex = goal;; vertex = parent[vertex]) {
            path.push_back(vertex);
            if (vertex == start) {
                break;
            }
        }
        reverse(path.begin(), path.end());
        return path;
    }

    vector<int> dfs(int start) const {
        vector<bool> visited(adjacency.size(), false);
        vector<int> order;
        dfsVisit(start, visited, order);
        return order;
    }
};

// Set ADT: separate-chaining buckets reject duplicate achievement IDs.
// The original EnemyTable is still used for enemy records.
class IntSet {
    static constexpr int bucketCount = 5;
    vector<int> buckets[bucketCount];

    int index(int x) const {
        return static_cast<unsigned int>(x) % bucketCount;
    }

public:
    bool contains(int x) const {
        for (int value : buckets[index(x)]) {
            if (value == x) {
                return true;
            }
        }
        return false;
    }

    bool add(int x) {
        if (contains(x)) {
            return false;
        }
        buckets[index(x)].push_back(x);
        return true;
    }

    vector<int> values() const {
        vector<int> result;
        for (const auto& bucket : buckets) {
            for (int value : bucket) {
                result.push_back(value);
            }
        }
        return result;
    }
};

// Bag ADT: allow duplicate shields and remove only one at a time.
class Bag {
    vector<string> items;

public:
    void add(string x) {
        items.push_back(x);
    }

    bool removeOne(string x) {
        for (auto i = items.begin(); i != items.end(); ++i) {
            if (*i == x) {
                items.erase(i);
                return true;
            }
        }
        return false;
    }

    const vector<string>& values() const {
        return items;
    }
};
#endif
```

## tests.cpp
```cpp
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
```
