
#include <iostream>
#include <vector>
#include <queue>
#include <stack>
using namespace std;

int n;
vector<vector<int>> graph;
vector<bool> visited;

void inputGraph() {
    cout << "Enter number of nodes: ";
    cin >> n;

    graph.resize(n);
    int e;
    cout << "Enter number of edges: ";
    cin >> e;

    cout << "Enter each edge (u v):\n";
    for (int i = 0; i < e; ++i) {
        int u, v;
        cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u); // because it's undirected
    }
}

void dfs(int start) {
    visited.assign(n, false);
    stack<int> s;
    s.push(start);

    cout << "DFS: ";
    while (!s.empty()) {
        int node = s.top(); s.pop();

        if (!visited[node]) {
            cout << node << " ";
            visited[node] = true;

            for (int i = graph[node].size() - 1; i >= 0; --i)
                if (!visited[graph[node][i]])
                    s.push(graph[node][i]);
        }
    }
    cout << endl;
}

void bfs(int start) {
    visited.assign(n, false);
    queue<int> q;
    q.push(start);
    visited[start] = true;

    cout << "BFS: ";
    while (!q.empty()) {
        int node = q.front(); q.pop();
        cout << node << " ";

        for (int neighbor : graph[node]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;//visited ko true krde aur add krde q mein ager wo pehelesehi visited hoga to fir wo nhi add hoga q mein kyuki loop nhi chalega
                q.push(neighbor);
            }
        }
    }
    cout << endl;
}

int main() {
    inputGraph();

    int start;
    cout << "Enter starting node: ";
    cin >> start;

    dfs(start);
    bfs(start);

    return 0;
}

