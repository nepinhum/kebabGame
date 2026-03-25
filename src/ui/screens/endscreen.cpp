#include "endscreen.h"

#include "core/appcontext.h"
#include "core/levelmanager.h"

#include <raylib.h>

namespace kebab {

ScreenCommand EndScreen::Update(AppContext& context, float dt) {
    (void)dt;
    if (IsKeyPressed(KEY_ESCAPE)) {
        return ScreenCommand::Quit;
    }
    if (IsKeyPressed(KEY_R)) {
        return ScreenCommand::RetryLevel;
    }
    if (IsKeyPressed(KEY_ENTER) || IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if (context.levelWon) {
            if (context.levels && context.currentLevel + 1 < context.levels->Count()) {
                return ScreenCommand::NextLevel;
            }
            return ScreenCommand::ReturnToStart;
        }
        return ScreenCommand::RetryLevel;
    }
    return ScreenCommand::None;
}

void EndScreen::Draw(const AppContext& context) const {
    ClearBackground(Color{12, 12, 14, 255});
    if (context.levelWon) {
        bool hasNext = context.levels && (context.currentLevel + 1 < context.levels->Count());
        DrawText("LEVEL COMPLETE", 40, 80, 36, RAYWHITE);
        DrawText(hasNext ? "Press Enter for Next Level" : "Press Enter to Return", 40, 140, 20, RAYWHITE);
        DrawText("Press R for Restart / Retry", 40, 160, 20, RAYWHITE);
    } else {
        // hmmh, empty fn :D
    }
    DrawText("Esc to Quit", 40, 180, 18, GRAY);
}

} 
