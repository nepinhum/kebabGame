#include "gameplayscreen.h"

#include "core/appcontext.h"
#include "core/levelmanager.h"
#include "game/gamestate.h"
#include "game/spawner.h"
#include "ui/hud.h"

#include <raylib.h>

namespace kebab {

GameplayScreen::GameplayScreen(Hud* hud)
    : hud_(hud) {}

ScreenCommand GameplayScreen::Update(AppContext& context, float dt) {
    if (!context.game || !context.spawner || !context.levels) {
        return ScreenCommand::None;
    }

    context.timeRemaining -= dt;
    if (context.timeRemaining <= 0.0f) {
        context.timeRemaining = 0.0f;
        context.levelFailed = true;
        context.levelWon = false;
        return ScreenCommand::RetryLevel;
    }

    context.game->Update(dt);
    context.spawner->Update(*context.game, dt);

    if (context.game->Lives() <= 0) {
        context.levelFailed = true;
        context.levelWon = false;
        return ScreenCommand::RetryLevel;
    }

    if (context.game->IsSkewerFull()) {
        context.levelWon = true;
        context.levelFailed = false;
        return ScreenCommand::NextLevel;
    }

    return ScreenCommand::None;
}

void GameplayScreen::Draw(const AppContext& context) const {
    if (!context.game || !context.levels || !hud_) {
        return;
    }
    ClearBackground(BLACK);
    context.game->Draw();
    const char* levelName = context.levels->Get(context.currentLevel).name.c_str();
    hud_->Draw(*context.game, context.timeRemaining, levelName);
}

} 
