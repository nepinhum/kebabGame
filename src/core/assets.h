#pragma once

#include "game/item.h"

#include <array>
#include <vector>

#include <raylib.h>

namespace kebab {

struct Animation {
    std::vector<Texture2D> frames;
    float fps = 12.0f;
};

class Assets {
public:
    void Load();
    void Unload();
    const Animation* GetAnimation(ItemType type) const;

private:
    std::array<Animation, kItemTypeCount> animations_;
};

} 
