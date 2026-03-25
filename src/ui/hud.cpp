#include "hud.h"

#include "game/gamestate.h"

#include <raylib.h>

namespace kebab {

void Hud::Draw(const GameState& game, float timeRemaining, const char* levelName) const {
    DrawText(TextFormat("Score: %d", game.Score()), 20, 20, 20, RAYWHITE);
    DrawText(TextFormat("Lives: %d", game.Lives()), 20, 46, 20, RAYWHITE);
    DrawText(TextFormat("Skewer: %d/%d", game.GetSkewer().FillCount(), game.TargetSkewerCount()),
                20, 72, 20, RAYWHITE);
    DrawText(TextFormat("Time: %d", static_cast<int>(timeRemaining)), 20, 98, 20, RAYWHITE);
    DrawText(TextFormat("Level: %s", levelName ? levelName : "Unknown"), 20, 124, 20, RAYWHITE);
}

}
