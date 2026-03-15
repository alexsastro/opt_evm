#pragma once
#include <vector>
#include "Point.h"

class TSPData {
public:
    explicit TSPData(const std::vector<Point>& points);
    size_t size() const { return points_.size(); }
    double distance(int i, int j) const { return distMatrix_[i][j]; }
    const Point& point(int i) const { return points_[i]; }
private:
    std::vector<Point> points_;
    std::vector<std::vector<double>> distMatrix_;
    void computeDistMatrix();
};
