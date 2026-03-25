#pragma once

#include "item.h"

#include <raylib.h>
#include <vector>

namespace kebab {

class Skewer {
public:
    void Reset();
    void Reset(int capacity);
    void Update(float dt, bool action);
    int TrySkewer(const ItemState& item);
    void Draw() const;

    Vector2 Origin() const;
    Vector2 Tip() const;
    Vector2 GetSlotPosition(int slotIndex) const;
    Vector2 Direction() const;
    float Length() const;
    int Capacity() const;
    int FillCount() const;
    bool IsThrusting() const;

private:
    Vector2 origin_ = {0.0f, 0.0f};
    Vector2 direction_ = {0.0f, -1.0f};
    float length_ = 0.0f;
    int capacity_ = 0;
    float thrustTimer_ = 0.0f;
    float thrustCooldown_ = 0.0f;
    float thrustExtension_ = 0.0f;
    bool thrusting_ = false;
    std::vector<ItemType> contents_;
};

} 
