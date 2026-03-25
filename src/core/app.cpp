#include "app.h"

#include "appcontext.h"
#include "config.h"
#include "levelmanager.h"
#include "assets.h"
#include "game/gamestate.h"
#include "game/spawner.h"
#include "ui/hud.h"
#include "ui/screens/endscreen.h"
#include "ui/screens/gameplayscreen.h"
#include "ui/screens/startscreen.h"

#include <raylib.h>

namespace kebab {

int App::Run() {
    InitWindow(config::kScreenWidth, config::kScreenHeight, "kebabGame");
    SetTargetFPS(config::kTargetFps);
    // SetWindowState(FLAG_WINDOW_UNDECORATED);
    // int monitor = GetCurrentMonitor();
    // SetWindowSize(GetMonitorWidth(monitor), GetMonitorHeight(monitor));
    // SetWindowPosition(0, 0);

    Assets assets;
    assets.Load();

    LevelManager levels;
    levels.LoadFromDir("assets/levels");

    GameState game(&assets);
    Spawner spawner;
    Hud hud;

    StartScreen startScreen;
    GameplayScreen gameplayScreen(&hud);
    EndScreen endScreen;

    AppContext context;
    context.assets = &assets;
    context.game = &game;
    context.spawner = &spawner;
    context.levels = &levels;
    context.currentLevel = 0;

    IScreen* activeScreen = &startScreen;

    auto startLevel = [&](int index) {
        if (!context.levels || context.levels->Count() == 0) {
            return;
        }
        context.currentLevel = index;
        const LevelConfig& level = context.levels->Get(index);
        context.timeRemaining = level.timeLimitSec;
        context.levelWon = false;
        context.levelFailed = false;
        context.game->ResetForLevel(level);
        SpawnerConfig spawnerConfig;
        spawnerConfig.intervalSec = level.spawnIntervalSec;
        spawnerConfig.minIntervalSec = level.spawnMinIntervalSec;
        spawnerConfig.rampDurationSec = level.spawnRampDurationSec;
        context.spawner->Configure(spawnerConfig);
        context.spawner->Reset();
    };

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        ScreenCommand command = activeScreen->Update(context, dt);
        if (command == ScreenCommand::Quit) {
            break;
        }
        if (command == ScreenCommand::StartGame) {
            if (context.levels && context.levels->Count() > 0) {
                startLevel(0);
                activeScreen = &gameplayScreen;
            }
        } else if (command == ScreenCommand::NextLevel) {
            if (context.currentLevel + 1 < context.levels->Count()) {
                startLevel(context.currentLevel + 1);
                activeScreen = &gameplayScreen;
            } else {
                activeScreen = &endScreen;
            }
        } else if (command == ScreenCommand::RetryLevel) {
            startLevel(context.currentLevel);
            activeScreen = &gameplayScreen;
        } else if (command == ScreenCommand::ReturnToStart) {
            activeScreen = &startScreen;
        }

        BeginDrawing();
        activeScreen->Draw(context);
        EndDrawing();
    }

    CloseWindow();
    assets.Unload();
    return 0;
}

} 
