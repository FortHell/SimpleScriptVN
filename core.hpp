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

enum class Anchors : uint16_t {
    TOPLEFT,
    TOPCENTER,
    TOPRIGHT,
    BOTTOMLEFT,
    BOTTOMCENTER,
    BOTTOMRIGHT,
    CENTERLEFT,
    CENTER,
    CENTERRIGHT
};

struct Sprite {
    uint32_t id = 0;
    std::string path = "";
    std::string name = "Character";
    int32_t posX = 0;
    int32_t posY = 0;
    bool visible = true;
    Anchors anchorType = Anchors::BOTTOMLEFT;

    void hide() const;
    void show() const;
    void move(int x, int y, int duration_ms = 0, bool async = false) const;
    void stop(bool onlyFFWD = false) const;
    void anchor(Anchors anch) const;
    void render() const;
    void echo(std::string_view msg, uint32_t time_ms = 0, std::string_view tempName = "SPRITENAME") const;
};

struct Instruction {
    uint32_t id = 0;
    std::string command = "";
};

Sprite SPRITE_SET(std::string_view name, std::string_view path, int x, int y);
void SLEEP(uint32_t time_ms);
void KILL();
void ECHO_NS(std::string_view msg, uint32_t time_ms = 0, std::string_view name = "");