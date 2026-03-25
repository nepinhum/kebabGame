#pragma once

#include "game/level.h"

#include <string>
#include <vector>

namespace kebab {

class LevelManager {
public:
    bool LoadFromDir(const std::string& dirPath);
    int Count() const;
    const LevelConfig& Get(int index) const;

private:
    std::vector<LevelConfig> levels_;
};

} 
