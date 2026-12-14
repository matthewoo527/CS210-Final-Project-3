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
