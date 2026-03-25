#include "assets.h"

#include "config.h"
#include "game/item.h"

namespace kebab {

static Animation LoadGifAnimation(const char* path) {
    Animation anim;
    int frames = 0;
    Image image = LoadImageAnim(path, &frames);
    if (image.data == nullptr || frames <= 0 || image.width <= 0 || image.height <= 0) {
        if (image.data != nullptr) {
            UnloadImage(image);
        }
        return anim;
    }

    int frameSize = GetPixelDataSize(image.width, image.height, image.format);
    anim.frames.reserve(frames);
    anim.fps = config::kItemAnimFps;

    for (int i = 0; i < frames; ++i) {
        unsigned char* frameData =
            reinterpret_cast<unsigned char*>(image.data) + frameSize * i;
        Image frame = image;
        frame.data = frameData;
        Texture2D tex = LoadTextureFromImage(frame);
        anim.frames.push_back(tex);
    }

    UnloadImage(image);
    return anim;
}

void Assets::Load() {
    int count = 0;
    const ItemDef* catalog = GetItemCatalog(&count);
    if (!catalog || count <= 0) {
        return;
    }

    for (int i = 0; i < count; ++i) {
        int idx = ToIndex(catalog[i].type);
        if (!animations_[idx].frames.empty()) {
            continue;
        }
        animations_[idx] = LoadGifAnimation(catalog[i].animPath);
    }
}

void Assets::Unload() {
    for (auto& anim : animations_) {
        for (auto& tex : anim.frames) {
            UnloadTexture(tex);
        }
        anim.frames.clear();
    }
}

const Animation* Assets::GetAnimation(ItemType type) const {
    return &animations_[ToIndex(type)];
}

} 
