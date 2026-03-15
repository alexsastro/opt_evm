#include "ThreeOpt.h"
#include <algorithm>

ThreeOpt::ThreeOpt(bool exhaustive) : exhaustive_(exhaustive) {}

bool ThreeOpt::improve(TSPSolution& sol) const {
    bool improved = false;
    if (exhaustive_) {
        while (tryThreeOpt(sol)) {
            improved = true;
        }
    } else {
        improved = tryThreeOpt(sol);
    }
    return improved;
}

bool ThreeOpt::tryThreeOpt(TSPSolution& sol) const {
    const auto& route = sol.getRoute();
    int n = static_cast<int>(route.size());

    for (int i = 0; i < n - 2; i++) {
        for (int j = i + 1; j < n - 1; j++) {
            for (int k = j + 1; k < n; k++) {
                for (int var = 1; var <= 4; var++) {
                    double delta = calculateDelta(sol, i, j, k, var);
                    if (delta < -1e-12) {
                        applyMove(sol, i, j, k, var);
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

double ThreeOpt::calculateDelta(const TSPSolution& sol, int i, int j, int k, int variant) const {
    const auto& route = sol.getRoute();
    const TSPData& data = sol.getData();
    int n = static_cast<int>(route.size());
    std::vector<int> newRoute = route;

    switch (variant) {
        case 1:
            std::reverse(newRoute.begin() + i + 1, newRoute.begin() + j + 1);
            break;
        case 2:
            std::reverse(newRoute.begin() + j + 1, newRoute.begin() + k + 1);
            break;
        case 3:
            std::reverse(newRoute.begin() + i + 1, newRoute.begin() + k + 1);
            break;
        case 4:
            {
                std::vector<int> seg1(route.begin(), route.begin() + i + 1);
                std::vector<int> seg2(route.begin() + j + 1, route.begin() + k + 1);
                std::vector<int> seg3(route.begin() + i + 1, route.begin() + j + 1);
                std::vector<int> seg4(route.begin() + k + 1, route.end());
                newRoute.clear();
                newRoute.insert(newRoute.end(), seg1.begin(), seg1.end());
                newRoute.insert(newRoute.end(), seg2.begin(), seg2.end());
                newRoute.insert(newRoute.end(), seg3.begin(), seg3.end());
                newRoute.insert(newRoute.end(), seg4.begin(), seg4.end());
            }
            break;
        default:
            return 0.0;
    }

    double newLength = 0.0;
    for (int idx = 0; idx < n; ++idx) {
        int from = newRoute[idx];
        int to = newRoute[(idx + 1) % n];
        newLength += data.distance(from, to);
    }
    return newLength - sol.totalDistance();
}

void ThreeOpt::applyMove(TSPSolution& sol, int i, int j, int k, int variant) const {
    const auto& route = sol.getRoute();
    int n = static_cast<int>(route.size());
    std::vector<int> newRoute = route;

    switch (variant) {
        case 1:
            std::reverse(newRoute.begin() + i + 1, newRoute.begin() + j + 1);
            break;
        case 2:
            std::reverse(newRoute.begin() + j + 1, newRoute.begin() + k + 1);
            break;
        case 3:
            std::reverse(newRoute.begin() + i + 1, newRoute.begin() + k + 1);
            break;
        case 4:
            {
                std::vector<int> seg1(route.begin(), route.begin() + i + 1);
                std::vector<int> seg2(route.begin() + j + 1, route.begin() + k + 1);
                std::vector<int> seg3(route.begin() + i + 1, route.begin() + j + 1);
                std::vector<int> seg4(route.begin() + k + 1, route.end());
                newRoute.clear();
                newRoute.insert(newRoute.end(), seg1.begin(), seg1.end());
                newRoute.insert(newRoute.end(), seg2.begin(), seg2.end());
                newRoute.insert(newRoute.end(), seg3.begin(), seg3.end());
                newRoute.insert(newRoute.end(), seg4.begin(), seg4.end());
            }
            break;
    }
    sol.setRoute(newRoute);
}
