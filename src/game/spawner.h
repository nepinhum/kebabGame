#pragma once

#include "gamestate.h"
#include "utils/random.h"

namespace kebab {

struct SpawnerConfig {
    float intervalSec = 0.95f;
    float minIntervalSec = 0.45f;
    float rampDurationSec = 90.0f;
};

class Spawner {
public:
    void Configure(const SpawnerConfig& config);
    void Reset();
    void Update(GameState& game, float dt);

private:
    float timeSinceSpawn_ = 0.0f;
    float elapsed_ = 0.0f;
    SpawnerConfig config_;
    Random rng_;
};

} 
