#include "startscreen.h"

#include "core/appcontext.h"
#include "core/levelmanager.h"

#include <raylib.h>

namespace kebab {

ScreenCommand StartScreen::Update(AppContext& context, float dt) {
    (void)dt;
    bool hasLevels = context.levels && context.levels->Count() > 0;
    if (IsKeyPressed(KEY_ENTER) || IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
        if (hasLevels) {
            return ScreenCommand::StartGame;
        }
    }
    if (IsKeyPressed(KEY_ESCAPE)) {
        return ScreenCommand::Quit;
    }
    return ScreenCommand::None;
}

void StartScreen::Draw(const AppContext& context) const {
    ClearBackground(Color{10, 12, 16, 255});
    DrawText("KEBAB SKEWER", 40, 80, 40, RAYWHITE);
    if (context.levels && context.levels->Count() > 0) {
        DrawText("Press Enter / Click to Play", 40, 160, 20, RAYWHITE);
    } else {
        DrawText("No levels found in assets/levels", 40, 160, 20, RAYWHITE);
    }
    DrawText("Esc to Quit", 40, 240, 18, GRAY);
}

} 
