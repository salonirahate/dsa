#include <iostream>
#include <vector>
using namespace std;

class Graph {
    int n;
    vector<string> cities;
    vector<vector<float>> time;

public:
    void create() {
        cout << "Enter number of cities: ";
        cin >> n;

        cities.resize(n);
        time.assign(n, vector<float>(n, 0));

        for (int i = 0; i < n; i++) {
            cout << "City " << i + 1 << ": ";
            cin >> cities[i];
        }

        for (int i = 0; i < n; i++) {
            int f;
            cout << "Flights from " << cities[i] << ": ";
            cin >> f;

            while (f--) {
                string dest;
                float t;
                cout << "To city: ";
                cin >> dest;
                cout << "Time: ";
                cin >> t;

                int j = findCity(dest);
                if (j != -1) time[i][j] = t;
                else cout << "City not found.\n";
            }
        }
    }

    void showMatrix() {
        cout << "\nTime Matrix:\n\t";
        for (string city : cities) cout << city << "\t";
        cout << "\n";

        for (int i = 0; i < n; i++) {
            cout << cities[i] << "\t";
            for (int j = 0; j < n; j++)
                cout << time[i][j] << "\t";
            cout << "\n";
        }
    }

    void showRoutes() {
        cout << "\nFlight Routes:\n";
        for (int i = 0; i < n; i++) {
            cout << cities[i] << " --> ";
            for (int j = 0; j < n; j++) {
                if (time[i][j] > 0)
                    cout << cities[j] << "(" << time[i][j] << "hr) ";
            }
            cout << "\n";
        }
    }

private:
    int findCity(string name) {
        for (int i = 0; i < n; i++)
            if (cities[i] == name) return i;
        return -1;
    }
};

int main() {
    Graph g;
    int opt;

    while (true) {
        cout << "\n--- MENU ---\n1. Create\n2. Matrix\n3. Routes\n4. Exit\nChoice: ";
        cin >> opt;
        if (opt == 1) g.create();
        else if (opt == 2) g.showMatrix();
        else if (opt == 3) g.showRoutes();
        else if (opt == 4) break;
        else cout << "Invalid.\n";
    }
    return 0;
}
