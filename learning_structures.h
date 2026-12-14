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
