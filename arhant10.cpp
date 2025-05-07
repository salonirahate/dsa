#include <iostream>
#include <vector>
#include <queue>
using namespace std;

int main() {
    int n;
    cout << "Enter the number of students: ";
    cin >> n;

    vector<int> marks(n);
    cout << "Enter the marks of the " << n << " students: ";
    for (int i = 0; i < n; i++) {
        cin >> marks[i];
    }

    priority_queue<int> maxheap;
    priority_queue<int, vector<int>,greater<int>> minheap;

    for (int i = 0; i < n; i++) {
        maxheap.push(marks[i]);
        minheap.push(marks[i]);
    }

    cout << "Maximum marks: " << maxheap.top() << endl;
    cout << "Minimum marks: " << minheap.top() << endl;


    return 0;
}