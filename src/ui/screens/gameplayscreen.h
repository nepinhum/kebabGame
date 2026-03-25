#pragma once

#include "core/screen.h"

namespace kebab {

class Hud;

class GameplayScreen : public IScreen {
public:
    explicit GameplayScreen(Hud* hud);
    ScreenCommand Update(AppContext& context, float dt) override;
    void Draw(const AppContext& context) const override;

private:
    Hud* hud_ = nullptr;
};

} 
