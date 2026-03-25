#pragma once

#include <raylib.h>

namespace kebab {

enum class ItemCategory {
    Edible,
    Hazard,
    Junk
};

enum class ItemType {
    Tomato,
    Carrot,
    Eggplant,
    Bomb
};

struct ItemDef {
    ItemType type;
    ItemCategory category;
    float radius;
    float mass;
    int points;
    const char* name;
    const char* animPath;
};

struct ItemState {
    ItemType type = ItemType::Tomato;
    Vector2 position = {0.0f, 0.0f};
    Vector2 velocity = {0.0f, 0.0f};
    float rotation = 0.0f;
    float rotationSpeed = 0.0f;
    int animFrame = 0;
    float animTimer = 0.0f;
    int frozenFrame = -1;
    int skewerSlot = -1;
    bool skewered = false;
    bool active = true;
};

constexpr int kItemTypeCount = 4;
inline int ToIndex(ItemType type) { return static_cast<int>(type); }

const ItemDef* GetItemCatalog(int* count);
const ItemDef* GetItemDef(ItemType type);

} 
