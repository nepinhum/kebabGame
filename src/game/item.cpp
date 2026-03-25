#include "item.h"

namespace kebab {

static const ItemDef kItemCatalog[] = {
    // type, category, radius, mass, points, identify, texture
    {ItemType::Tomato, ItemCategory::Edible, 18.0f, 1.0f, 10, "Tomato", "assets/gifs/tomato.gif"},
    {ItemType::Carrot, ItemCategory::Edible, 20.0f, 1.1f, 12, "Carrot", "assets/gifs/carrot.gif"},
    {ItemType::Eggplant, ItemCategory::Edible, 22.0f, 1.2f, 14, "Eggplant", "assets/gifs/eggplant.gif"},
    {ItemType::Bomb, ItemCategory::Hazard, 24.0f, 2.0f, -50, "Bomb", "assets/gifs/pepper.gif"},
};

const ItemDef* GetItemCatalog(int* count) {
    if (count) {
        *count = static_cast<int>(sizeof(kItemCatalog) / sizeof(kItemCatalog[0]));
    }
    return kItemCatalog;
}

const ItemDef* GetItemDef(ItemType type) {
    for (const auto& def : kItemCatalog) {
        if (def.type == type) {
            return &def;
        }
    }
    return nullptr;
}

} 
