#pragma once

#include <cstdint>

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
    void hide() const;
    void show() const;
    void move(int x, int y, int duration_ms = 0) const;
    void stop(bool onlyFFWD = false) const;
};

struct Instruction {
    uint32_t id = 0;
    Opcodes command = Opcodes::NO_OP;
};

Sprite SPRITE_SET(std::string_view path, int x, int y);