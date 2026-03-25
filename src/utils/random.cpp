#include "random.h"

#include <chrono>

namespace kebab {

Random::Random() {
    auto seed = static_cast<unsigned int>(
        std::chrono::high_resolution_clock::now().time_since_epoch().count());
    rng_.seed(seed);
}

int Random::RangeInt(int minInclusive, int maxInclusive) {
    std::uniform_int_distribution<int> dist(minInclusive, maxInclusive);
    return dist(rng_);
}

float Random::RangeFloat(float minInclusive, float maxInclusive) {
    std::uniform_real_distribution<float> dist(minInclusive, maxInclusive);
    return dist(rng_);
}

}
