#include "Knapsack.h"
#include <algorithm>
#include <iostream>

using namespace std;

Knapsack::Knapsack(int n, int W) : capacity(W), bestValue(0) {
    items.reserve(n);
}

void Knapsack::addItem(int value, int weight) {
    items.emplace_back(value, weight);
}

double Knapsack::calculateBound(Node& node) {
    if (node.weight >= capacity) return 0;

    double totalValue = node.value;
    double remainingCapacity = capacity - node.weight;

    for (int i = node.level + 1; i < items.size(); i++) {
        if (items[i].getWeight() <= remainingCapacity) {
            remainingCapacity -= items[i].getWeight();
            totalValue += items[i].getValue();
        } else {
            totalValue += items[i].getRatio() * remainingCapacity;
            break;
        }
    }
    return totalValue;
}

void Knapsack::branchAndBound(Node node) {
    if (node.weight > capacity) return;
    if (node.bound <= bestValue) return;

    if (node.level == items.size() - 1) {
        if (node.value > bestValue) {
            bestValue = node.value;
            bestItems = node.taken;
        }
        return;
    }

    int nextLevel = node.level + 1;

    Node take = node;
    take.level = nextLevel;
    take.value += items[nextLevel].getValue();
    take.weight += items[nextLevel].getWeight();
    take.taken[nextLevel] = true;
    take.bound = calculateBound(take);

    Node dontTake = node;
    dontTake.level = nextLevel;
    dontTake.taken[nextLevel] = false;
    dontTake.bound = calculateBound(dontTake);

    if (take.bound >= dontTake.bound) {
        branchAndBound(take);
        branchAndBound(dontTake);
    } else {
        branchAndBound(dontTake);
        branchAndBound(take);
    }
}

int Knapsack::solve() {
    std::sort(items.begin(), items.end(), Item::compareByRatio);

    Node root;
    root.level = -1;
    root.value = 0;
    root.weight = 0;
    root.taken.resize(items.size(), false);
    root.bound = calculateBound(root);

    branchAndBound(root);
    return bestValue;
}

void Knapsack::printSolution() const {
    cout << "best value: " << bestValue << "\n";
    cout << "items:\n";

    int totalWeight = 0;
    for (int i = 0; i < items.size(); i++) {
        if (bestItems[i]) {
            cout << "  Item " << i + 1
                 << " (v: " << items[i].getValue()
                 << ", w: " << items[i].getWeight() << ")\n";
            totalWeight += items[i].getWeight();
        }
    }
    cout << "Total weight: " << totalWeight << "/" << capacity << "\n";
}

