#ifndef KNAPSACK_H
#define KNAPSACK_H

#include <vector>
#include "Item.h"

class Knapsack {
private:
    std::vector<Item> items;
    int capacity;
    int bestValue;
    std::vector<bool> bestItems;

    struct Node {
        int level;
        int value;
        int weight;
        double bound;
        std::vector<bool> taken;
    };

    double calculateBound(Node& node);
    void branchAndBound(Node node);

public:
    Knapsack(int n, int W);
    void addItem(int value, int weight);
    int solve();
    void printSolution() const;
};

#endif // KNAPSACK_H
