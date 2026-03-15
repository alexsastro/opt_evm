#include <iostream>
#include "Knapsack.h"

using namespace std;

int main() {
    int N, W;
    cout << "N: ";
    cin >> N;
    cout << "W: ";
    cin >> W;

    Knapsack knapsack(N, W);

    cout << "v w:\n";
    for (int i = 0; i < N; i++) {
        int v, w;
        cin >> v >> w;
        knapsack.addItem(v, w);
    }

    int result = knapsack.solve();
    knapsack.printSolution();

    return 0;
}

