#include "TwoOpt.h"
#include <algorithm>

TwoOpt::TwoOpt(bool exhaustive) : exhaustive_(exhaustive) {}

bool TwoOpt::improve(TSPSolution& sol) const {
    bool improved = false;
    if (exhaustive_) {
        while (tryTwoOpt(sol)) {
            improved = true;
        }
    } else {
        improved = tryTwoOpt(sol);
    }
    return improved;
}

bool TwoOpt::tryTwoOpt(TSPSolution& sol) const {
    const auto& route = sol.getRoute();
    const TSPData& data = sol.getData();
    int n = static_cast<int>(route.size());

    for (int i = 0; i < n - 1; i++) {
        int i1 = route[i];
        int i2 = route[(i + 1) % n];
        for (int j = i + 1; j < n; ++j) {
            if ((i + 1) % n == j) continue;
            int j1 = route[j];
            int j2 = route[(j + 1) % n];

            double delta = -data.distance(i1, i2) - data.distance(j1, j2)
                           + data.distance(i1, j1) + data.distance(i2, j2);

            if (delta < -1e-12) {
                int start = i + 1;
                int end = j;
                std::vector<int> newRoute = route;
                std::reverse(newRoute.begin() + start, newRoute.begin() + end + 1);
                sol.setRoute(newRoute);
                return true;
            }
        }
    }
    return false;
}
