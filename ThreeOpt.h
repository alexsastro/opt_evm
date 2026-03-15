#pragma once
#include "LocalSearch.h"

class ThreeOpt : public LocalSearch {
public:
    explicit ThreeOpt(bool exhaustive = true);
    virtual bool improve(TSPSolution& sol) const override;
private:
    bool exhaustive_;
    bool tryThreeOpt(TSPSolution& sol) const;
    double calculateDelta(const TSPSolution& sol, int i, int j, int k, int variant) const;
    void applyMove(TSPSolution& sol, int i, int j, int k, int variant) const;
};
