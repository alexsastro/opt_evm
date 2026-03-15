#include <iostream>
#include <vector>
#include "Point.h"
#include "TSPData.h"
#include "TSPSolution.h"
#include "TwoOpt.h"
#include "ThreeOpt.h"

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<Point> points;
    points.reserve(n);
    for (int i = 0; i < n; i++) {
        double x, y;
        cin >> x >> y;
        points.emplace_back(x, y);
    }

    TSPData data(points);

    TSPSolution sol(data);
    cout << "Initial solution:\n";
    sol.print();

    TwoOpt twoOpt(true);
    twoOpt(sol);
    cout << "After 2-opt:\n";
    sol.print();

    ThreeOpt threeOpt(true);
    threeOpt(sol);
    cout << "After 3-opt:\n";
    sol.print();

    auto applyOptimizer = [](TSPSolution& s, const LocalSearch& opt) {
        opt(s);
    };

    vector<int> randomRoute = {0, 2, 4, 1, 3};
    TSPSolution sol2(data, randomRoute);
    cout << "\nAnother initial solution:\n";
    sol2.print();

    applyOptimizer(sol2, twoOpt);
    cout << "After applying 2-opt via function:\n";
    sol2.print();

    return 0;
}
