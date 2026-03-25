#pragma once

#include <random>

namespace kebab {

class Random {
public:
    Random();
    int RangeInt(int minInclusive, int maxInclusive);
    float RangeFloat(float minInclusive, float maxInclusive);

private:
    std::mt19937 rng_;
};

}
