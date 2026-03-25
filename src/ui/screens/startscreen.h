#pragma once

#include "core/screen.h"

namespace kebab {

class StartScreen : public IScreen {
public:
    ScreenCommand Update(AppContext& context, float dt) override;
    void Draw(const AppContext& context) const override;
};

} 
