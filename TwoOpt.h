#pragma once
#include "LocalSearch.h"

class TwoOpt : public LocalSearch {
public:
    explicit TwoOpt(bool exhaustive = true);
    virtual bool improve(TSPSolution& sol) const override;
private:
    bool exhaustive_;
    bool tryTwoOpt(TSPSolution& sol) const;
};
