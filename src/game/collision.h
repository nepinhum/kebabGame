#pragma once

#include "item.h"
#include "skewer.h"

namespace kebab {

class Collision {
public:
    static bool IntersectsSkewer(const ItemState& item, const Skewer& skewer);
};

} 
