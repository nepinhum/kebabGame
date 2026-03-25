#include "spawner.h"

#include "core/config.h"
#include "item.h"

namespace kebab {

void Spawner::Configure(const SpawnerConfig& config) { config_ = config; }

void Spawner::Reset() {
    timeSinceSpawn_ = 0.0f;
    elapsed_ = 0.0f;
}

void Spawner::Update(GameState& game, float dt) {
    timeSinceSpawn_ += dt;
    elapsed_ += dt;

    float rampT = config_.rampDurationSec > 0.0f
        ? elapsed_ / config_.rampDurationSec
        : 1.0f;
    if (rampT > 1.0f) {
        rampT = 1.0f;
    }
    float interval = config_.intervalSec +
        (config_.minIntervalSec - config_.intervalSec) * rampT;

    if (timeSinceSpawn_ < interval) {
        return;
    }
    timeSinceSpawn_ = 0.0f;

    int count = 0;
    const ItemDef* catalog = GetItemCatalog(&count);
    if (!catalog || count <= 0) {
        return;
    }

    if (static_cast<int>(game.Items().size()) >= config::kMaxActiveItems) {
        return;
    }

    int idx = rng_.RangeInt(0, count - 1);
    const ItemDef& def = catalog[idx];

    float spawnY = -60.0f;
    float xMin = config::kScreenWidth * 0.45f;
    float xMax = config::kScreenWidth * 0.55f;

    if (xMin < config::kScreenWidth * 0.35f) xMin = config::kScreenWidth * 0.35f;
    if (xMax > config::kScreenWidth * 0.8f) xMax = config::kScreenWidth * 0.8f;
    if (xMin > xMax) {
        float mid = (xMin + xMax) * 0.5f;
        xMin = mid;
        xMax = mid;
    }

    Vector2 spawnPos = {rng_.RangeFloat(xMin, xMax), spawnY};

    ItemState item;
    item.type = def.type;
    item.position = spawnPos;
    item.velocity = {rng_.RangeFloat(-20.0f, 20.0f), rng_.RangeFloat(80.0f, 150.0f)};
    item.rotation = rng_.RangeFloat(0.0f, 360.0f);
    item.rotationSpeed = rng_.RangeFloat(-140.0f, 140.0f);
    item.skewered = false;
    item.active = true;

    game.Items().push_back(item);
}

} 
