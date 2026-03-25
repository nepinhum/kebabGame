#pragma once

namespace kebab {

class Assets;
class GameState;
class Spawner;
class LevelManager;

struct AppContext {
    Assets* assets = nullptr;
    GameState* game = nullptr;
    Spawner* spawner = nullptr;
    LevelManager* levels = nullptr;
    int currentLevel = 0;
    float timeRemaining = 0.0f;
    bool levelWon = false;
    bool levelFailed = false; // unused for now, mb a fail counter?
};

} 
