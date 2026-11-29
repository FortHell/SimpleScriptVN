#include "core.hpp"

#include <string>
#include <string_view>
#include <vector>
#include <cstdint>

std::vector<Sprite> sprites;
uint32_t next_id = 0;

Sprite SPRITE_SET(std::string_view path, int x, int y) {
    Sprite temp;
    temp.id = next_id;
    temp.path = path;
    temp.posX = x;
    temp.posY = y;

    ++next_id;
    sprites.push_back(temp);

    return temp;
}

void SPRITE_HIDE(uint32_t id) {
    for (auto& sprite : sprites) {
        if (sprite.id == id) {
            sprite.visible = false;
            break;
        }
    }
}

void SPRITE_SHOW(uint32_t id) {
    for (auto& sprite : sprites) {
        if (sprite.id == id) {
            sprite.visible = true;
            break;
        }
    }
}

void Sprite::hide() const {
    SPRITE_HIDE(this->id);
}

void Sprite::show() const {
    SPRITE_SHOW(this->id);
}