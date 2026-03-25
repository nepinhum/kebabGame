#pragma once

namespace kebab {

class GameState;

class Hud {
public:
    void Draw(const GameState& game, float timeRemaining, const char* levelName) const;
};

}
