#include "skewer.h"

#include "core/config.h"

#include <raylib.h>

#include <cmath>

namespace kebab {

void Skewer::Reset() {
    Reset(static_cast<int>(config::kSkewerCapacity));
}

void Skewer::Reset(int capacity) {
    float tipX = 120.0f;
    float tipY = config::kScreenHeight * 0.7f;
    float angleRad = 45.0f * (3.1415926f / 180.0f);
    direction_ = {std::cos(angleRad), -std::sin(angleRad)};
    origin_ = {tipX - direction_.x * config::kSkewerLength,
               tipY - direction_.y * config::kSkewerLength};
    length_ = config::kSkewerLength;
    capacity_ = capacity;
    contents_.clear();
    thrustTimer_ = 0.0f;
    thrustCooldown_ = 0.0f;
    thrustExtension_ = 0.0f;
    thrusting_ = false;
}

void Skewer::Update(float dt, bool action) {
    if (thrustCooldown_ > 0.0f) {
        thrustCooldown_ -= dt;
        if (thrustCooldown_ < 0.0f) {
            thrustCooldown_ = 0.0f;
        }
    }

    if (action && !thrusting_ && thrustCooldown_ <= 0.0f) {
        thrusting_ = true;
        thrustTimer_ = 0.0f;
        thrustCooldown_ = config::kSkewerThrustCooldown;
    }

    if (thrusting_) {
        thrustTimer_ += dt;
        float duration = config::kSkewerThrustDuration;
        float t = duration > 0.0f ? thrustTimer_ / duration : 1.0f;
        if (t >= 1.0f) {
            t = 1.0f;
            thrusting_ = false;
        }
        thrustExtension_ = std::sin(t * 3.1415926f) * config::kSkewerThrustDistance;
    } else {
        thrustExtension_ = 0.0f;
    }
}

int Skewer::TrySkewer(const ItemState& item) {
    if (static_cast<int>(contents_.size()) >= capacity_) {
        return -1;
    }
    contents_.push_back(item.type);
    return static_cast<int>(contents_.size()) - 1;
}

void Skewer::Draw() const {
    Vector2 tip = {origin_.x + direction_.x * (length_ + thrustExtension_),
                   origin_.y + direction_.y * (length_ + thrustExtension_)};
    DrawLineEx(origin_, tip, config::kSkewerThickness, BROWN);
}

Vector2 Skewer::Origin() const { return origin_; }
Vector2 Skewer::Tip() const { return {origin_.x + direction_.x * (length_ + thrustExtension_),
                                      origin_.y + direction_.y * (length_ + thrustExtension_)}; }
Vector2 Skewer::GetSlotPosition(int slotIndex) const {
    if (slotIndex < 0) {
        return Tip();
    }
    float offset = config::kSkewerItemSpacing * static_cast<float>(slotIndex + 1);
    Vector2 tip = Tip();
    return {tip.x - direction_.x * offset, tip.y - direction_.y * offset};
}
Vector2 Skewer::Direction() const { return direction_; }
float Skewer::Length() const { return length_; }
int Skewer::Capacity() const { return capacity_; }
int Skewer::FillCount() const { return static_cast<int>(contents_.size()); }
bool Skewer::IsThrusting() const { return thrusting_; }

} 
