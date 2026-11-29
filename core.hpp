#pragma once

#include <cstdint>
#include <string>
#include <string_view>

enum class Opcodes : uint16_t {
    NO_OP,
    BG_SET,
    BG_RESIZE,
    BG_SWAP,
    SPRITE_SET,
    SPRITE_HIDE,
    SPRITE_SHOW,
    SPRITE_MOVE,
    SPRITE_STOP,
    ECHO,
    SLEEP,
    SKIP,
    KILL
};

struct Sprite {
    uint32_t id = 0;
    std::string path = "";
    uint16_t posX = 0;
    uint16_t posY = 0;
    bool visible = true;

    void hide() const;
    void show() const;
    void move(int x, int y, int duration_ms = 0) const;
    void stop(bool onlyFFWD = false) const;
};

struct Instruction {
    uint32_t id = 0;
    std::string command = "";
};

Sprite SPRITE_SET(std::string_view path, int x, int y);
void SPRITE_HIDE(uint32_t id);
void SPRITE_SHOW(uint32_t id);