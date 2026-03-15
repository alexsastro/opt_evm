#pragma once
#include "TSPSolution.h"

class LocalSearch {
public:
    virtual ~LocalSearch() = default;
    virtual bool improve(TSPSolution& sol) const = 0;
    bool operator()(TSPSolution& sol) const {
        return improve(sol);
    }
};
