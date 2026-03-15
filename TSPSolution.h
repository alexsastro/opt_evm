#pragma once
#include <vector>
#include "TSPData.h"

class TSPSolution {
public:
    explicit TSPSolution(const TSPData& data);
    TSPSolution(const TSPData& data, const std::vector<int>& route);
    double totalDistance() const { return totalDist_; }
    const std::vector<int>& getRoute() const { return route_; }
    const TSPData& getData() const { return data_; }
    void setRoute(const std::vector<int>& newRoute);
    void recomputeTotalDistance();
    void reverseSegment(int start, int end);
    void print() const;
private:
    const TSPData& data_;
    std::vector<int> route_;
    double totalDist_;
};
