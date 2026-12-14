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
