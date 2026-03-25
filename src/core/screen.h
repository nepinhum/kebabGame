#pragma once

namespace kebab {

struct AppContext;

enum class ScreenCommand {
    None,
    StartGame,
    NextLevel,
    RetryLevel,
    ReturnToStart,
    Quit
};

class IScreen {
public:
    virtual ~IScreen() = default;
    virtual ScreenCommand Update(AppContext& context, float dt) = 0;
    virtual void Draw(const AppContext& context) const = 0;
};

} 
