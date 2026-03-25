#include "gamestate.h"

#include "core/assets.h"
#include "core/config.h"
#include <raylib.h>

namespace kebab {

GameState::GameState(const Assets* assets)
    : items_() {
    assets_ = assets;
    items_.reserve(config::kMaxActiveItems);
    gravity_ = config::kGravity;
    targetSkewerCount_ = static_cast<int>(config::kSkewerCapacity);
    skewer_.Reset(targetSkewerCount_);
    score_ = 0;
    lives_ = config::kStartingLives;
}

void GameState::SetAssets(const Assets* assets) { assets_ = assets; }

void GameState::ResetForLevel(const LevelConfig& level) {
    items_.clear();
    gravity_ = level.gravity;
    targetSkewerCount_ = level.skewerCapacity;
    skewer_.Reset(targetSkewerCount_);
    score_ = 0;
    lives_ = config::kStartingLives;
}

void GameState::Update(float dt) {
    bool action = IsKeyPressed(KEY_SPACE) || IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
    skewer_.Update(dt, action);

    for (auto& item : items_) {
        if (!item.active) {
            continue;
        }
        if (item.skewered) {
            item.position = skewer_.GetSlotPosition(item.skewerSlot);
            continue;
        }
        item.velocity.y += gravity_ * dt;
        item.position.x += item.velocity.x * dt;
        item.position.y += item.velocity.y * dt;
        item.rotation += item.rotationSpeed * dt;

        if (assets_) {
            const Animation* anim = assets_->GetAnimation(item.type);
            if (anim && anim->fps > 0.0f && !anim->frames.empty()) {
                float frameTime = 1.0f / anim->fps;
                item.animTimer += dt;
                while (item.animTimer >= frameTime) {
                    item.animTimer -= frameTime;
                    item.animFrame = (item.animFrame + 1) % static_cast<int>(anim->frames.size());
                }
            }
        }

        const float pad = 120.0f;
        if (item.position.y > config::kScreenHeight + pad ||
            item.position.x < -pad ||
            item.position.x > config::kScreenWidth + pad) {
            item.active = false;
        }
    }
    if (!skewer_.IsThrusting()) {
        return;
    }

    Vector2 tip = skewer_.Tip();
    int bestIndex = -1;
    float bestDistSq = 0.0f;

    for (int i = 0; i < static_cast<int>(items_.size()); ++i) {
        auto& item = items_[i];
        if (!item.active || item.skewered) {
            continue;
        }
        const ItemDef* def = GetItemDef(item.type);
        float radius = def ? def->radius : 18.0f;
        float dx = item.position.x - tip.x;
        float dy = item.position.y - tip.y;
        float distSq = dx * dx + dy * dy;
        float threshold = radius + 12.0f;
        if (distSq <= threshold * threshold) {
            if (bestIndex == -1 || distSq < bestDistSq) {
                bestIndex = i;
                bestDistSq = distSq;
            }
        }
    }

    if (bestIndex != -1) {
        auto& item = items_[bestIndex];
        const ItemDef* def = GetItemDef(item.type);
        if (def && def->category == ItemCategory::Edible) {
            int slot = skewer_.TrySkewer(item);
            if (slot >= 0) {
                item.skewered = true;
                item.skewerSlot = slot;
                item.velocity = {0.0f, 0.0f};
                item.rotationSpeed = 0.0f;
                item.position = skewer_.GetSlotPosition(slot);
                item.frozenFrame = item.animFrame;
                AddScore(def->points);
            }
        } else {
            item.active = false;
            LoseLife();
        }
    }
}

void GameState::Draw() const {
    skewer_.Draw();
    for (const auto& item : items_) {
        if (!item.active) {
            continue;
        }
        if (assets_) {
            const Animation* anim = assets_->GetAnimation(item.type);
            if (anim && !anim->frames.empty()) {
                int frame = item.skewered && item.frozenFrame >= 0 ? item.frozenFrame : item.animFrame;
                frame = frame % static_cast<int>(anim->frames.size());
                const Texture2D& tex = anim->frames[frame];
                Rectangle src = {0.0f, 0.0f, static_cast<float>(tex.width), static_cast<float>(tex.height)};
                Rectangle dst = {item.position.x, item.position.y,
                                 static_cast<float>(tex.width), static_cast<float>(tex.height)};
                Vector2 origin = {static_cast<float>(tex.width) * 0.5f, static_cast<float>(tex.height) * 0.5f};
                DrawTexturePro(tex, src, dst, origin, item.rotation, WHITE);
                continue;
            }
        }
        DrawCircleV(item.position, 14.0f, item.skewered ? GREEN : ORANGE);
    }
}

std::vector<ItemState>& GameState::Items() { return items_; }
const std::vector<ItemState>& GameState::Items() const { return items_; }

Skewer& GameState::GetSkewer() { return skewer_; }
const Skewer& GameState::GetSkewer() const { return skewer_; }

int GameState::Score() const { return score_; }
int GameState::Lives() const { return lives_; }
int GameState::TargetSkewerCount() const { return targetSkewerCount_; }
bool GameState::IsSkewerFull() const { return skewer_.FillCount() >= targetSkewerCount_; }

void GameState::AddScore(int points) { score_ += points; }
void GameState::LoseLife() { lives_ = lives_ > 0 ? lives_ - 1 : 0; }

} 
