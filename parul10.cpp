#include <iostream>
#include <vector>
using namespace std;


void buildHeap(vector<int>& heap, int index, bool isMinHeap) {
    int parent = (index - 1) / 2;
    while (index > 0 &&
           ((isMinHeap && heap[index] < heap[parent]) ||
            (!isMinHeap && heap[index] > heap[parent]))) {
        swap(heap[index], heap[parent]);
        index = parent;
        parent = (index - 1) / 2;
    }
}

// Function to insert into heap
void insertHeap(vector<int>& heap, int value, bool isMinHeap) {
    heap.push_back(value);
    buildHeap(heap, heap.size() - 1, isMinHeap);
}

int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    vector<int> maxHeap, minHeap;
    int mark;

    cout << "Enter marks of " << n << " students:\n";
    for (int i = 0; i < n; ++i) {
        cin >> mark;
        insertHeap(maxHeap, mark, false); // Max-Heap
        insertHeap(minHeap, mark, true);  // Min-Heap
    }

    cout << "\nMaximum marks: " << maxHeap[0] << endl;
    cout << "Minimum marks: " << minHeap[0] << endl;

    return 0;
}