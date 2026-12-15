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
