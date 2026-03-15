#ifndef ITEM_H
#define ITEM_H

#include <vector>

class Item {
private:
    int value;
    int weight;
    double ratio;

public:
    Item(int v = 0, int w = 0);
    int getValue() const;
    int getWeight() const;
    double getRatio() const;

    static bool compareByRatio(const Item& a, const Item& b);

    friend class Knapsack;
};

#endif // ITEM_H
