#include "TSPData.h"

TSPData::TSPData(const std::vector<Point>& points) : points_(points) {
    computeDistMatrix();
}

void TSPData::computeDistMatrix() {
    size_t n = points_.size();
    distMatrix_.assign(n, std::vector<double>(n, 0.0));
    for (size_t i = 0; i < n; i++) {
        for (size_t j = i + 1; j < n; ++j) {
            double d = points_[i].distanceTo(points_[j]);
            distMatrix_[i][j] = d;
            distMatrix_[j][i] = d;
        }
    }
}
