#include "Item.h"

Item::Item(int v, int w) : value(v), weight(w) {
    ratio = (double)value / weight;
}

int Item::getValue() const {
    return value;
}

int Item::getWeight() const {
    return weight;
}

double Item::getRatio() const {
    return ratio;
}

bool Item::compareByRatio(const Item& a, const Item& b) {
    return a.ratio > b.ratio;
}
