#include "TSPSolution.h"
#include <algorithm>
#include <iostream>

TSPSolution::TSPSolution(const TSPData& data) : data_(data) {
    size_t n = data_.size();
    route_.resize(n);
    for (size_t i = 0; i < n; i++) route_[i] = static_cast<int>(i);
    recomputeTotalDistance();
}

TSPSolution::TSPSolution(const TSPData& data, const std::vector<int>& route)
    : data_(data), route_(route) {
    recomputeTotalDistance();
}

void TSPSolution::setRoute(const std::vector<int>& newRoute) {
    route_ = newRoute;
    recomputeTotalDistance();
}

void TSPSolution::recomputeTotalDistance() {
    totalDist_ = 0.0;
    size_t n = route_.size();
    for (size_t i = 0; i < n; i++) {
        int from = route_[i];
        int to = route_[(i + 1) % n];
        totalDist_ += data_.distance(from, to);
    }
}

void TSPSolution::reverseSegment(int start, int end) {
    std::reverse(route_.begin() + start, route_.begin() + end + 1);
    recomputeTotalDistance();
}

void TSPSolution::print() const {
    for (int x : route_) std::cout << x << " ";
    std::cout << "| distance: " << totalDist_ << std::endl;
}
