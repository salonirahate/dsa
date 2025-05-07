#include <iostream>
using namespace std;

#define MAX 20

// A node that stores the value (marks in our case)
class Node {
public:
    int data;
    Node(int val) : data(val) {}
};

// Heap class to manage all heap operations
class MaxHeap {
    Node* heap[MAX];  // Array of pointers to nodes
    int size;         // Current number of elements
    int capacity;     // Maximum size of the heap

public:
    MaxHeap(int cap) {
        capacity = cap;
        size = 0;
        for (int i = 0; i < MAX; i++) {
            heap[i] = NULL;
        }
    }

    // Restore heap upwards (used after insertion)
    void heapifyUp(int index) {
        int parent = (index - 1) / 2;
        Node* temp = heap[index];

        // Move up until heap property is satisfied
        while (index > 0 && heap[parent]->data < temp->data) {
            heap[index] = heap[parent];
            index = parent;
            parent = (parent - 1) / 2;
        }
        heap[index] = temp;
    }

    // Restore heap downwards (used after deletion)
    void heapifyDown(int index) {
        Node* top = heap[index];
        int largerChild;


        while (index < size / 2) {
            int left = 2 * index + 1;
            int right = left + 1;

            // Find the larger child
            if (right < size && heap[left]->data < heap[right]->data)
                largerChild = right;
            else
                largerChild = left;

            // If parent is bigger than both children, stop
            if (top->data >= heap[largerChild]->data)
                break;

            heap[index] = heap[largerChild];  // Move child up
            index = largerChild;
        }
        heap[index] = top;
    }

    // Insert a new value into the heap
    bool insert(int value) {
        if (size == capacity) return false;

        Node* newNode = new Node(value);
        heap[size] = newNode;
        heapifyUp(size);
        size++;
        return true;
    }

    // Delete the maximum value (root of heap)
    void deleteMax() {
        if (size == 0) return;

        heap[0] = heap[--size];  // Replace root with last node
        heapifyDown(0);         // Fix the heap
    }

    // Display the heap as an array
    void display() {
        cout << "\nHeap as array: ";
        for (int i = 0; i < size; i++) {
            cout << heap[i]->data << " ";
        }
        cout << endl;
    }

    // Find and show maximum and minimum scores
    void showMaxMin() {
        int maxScore = heap[0]->data;
        int minScore = heap[size / 2]->data;

        // The leaves (second half of heap) will have the smallest elements
        for (int i = size / 2 + 1; i < size; i++) {
            if (heap[i]->data < minScore) {
                minScore = heap[i]->data;
            }
        }

        cout << "Maximum Score: " << maxScore << endl;
        cout << "Minimum Score: " << minScore << endl;
    }
};

int main() {
    MaxHeap h(15);  // Create a heap of size 15
    int score;

    // Insert 12 students' scores
    for (int i = 0; i < 12; i++) {
        cout << "Enter marks for student " << (i + 1) << ": ";
        cin >> score;
        h.insert(score);
    }

    h.display();
    h.showMaxMin();

    // Delete the top score
    h.deleteMax();
    cout << "\nAfter deleting the top score:" << endl;
    h.display();

    return 0;
}
