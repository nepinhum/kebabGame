#pragma once

#include "item.h"
#include "level.h"
#include "skewer.h"

#include <vector>

namespace kebab {

class Assets;

class GameState {
public:
    explicit GameState(const Assets* assets = nullptr);
    void SetAssets(const Assets* assets);

    void Update(float dt);
    void Draw() const;
    void ResetForLevel(const LevelConfig& level);

    std::vector<ItemState>& Items();
    const std::vector<ItemState>& Items() const;

    Skewer& GetSkewer();
    const Skewer& GetSkewer() const;

    int Score() const;
    int Lives() const;
    int TargetSkewerCount() const;
    bool IsSkewerFull() const;

    void AddScore(int points);
    void LoseLife();

private:
    std::vector<ItemState> items_;
    Skewer skewer_;
    const Assets* assets_ = nullptr;
    float gravity_ = 0.0f;
    int targetSkewerCount_ = 0;
    int score_ = 0;
    int lives_ = 0;
};

} 
