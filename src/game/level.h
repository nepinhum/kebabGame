#pragma once

#include <string>

namespace kebab {

struct LevelConfig {
    std::string id;
    std::string name;
    float timeLimitSec = 30.0f;
    int skewerCapacity = 6;
    float spawnIntervalSec = 0.95f;
    float spawnMinIntervalSec = 0.45f;
    float spawnRampDurationSec = 90.0f;
    float gravity = 520.0f;
};

} 
