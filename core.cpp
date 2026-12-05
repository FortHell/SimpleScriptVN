#include "core.hpp"

#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <cstdint>
#include <thread>
#include <chrono>

namespace {
std::vector<Sprite> sprites;
}

Sprite SPRITE_SET(std::string_view name, std::string_view path, int x, int y) {
    Sprite temp;
    temp.id = sprites.size();
    temp.name = name;
    temp.path = path;
    temp.posX = x;
    temp.posY = y;

    sprites.push_back(temp);

    return temp;
}

// Pauses the thread for a set amount of milliseconds
void SLEEP(uint32_t time_ms) {
    std::this_thread::sleep_for(std::chrono::milliseconds(time_ms));
}

// Terminates the thread
void KILL() {
    // Todo
}

void ECHO_NS(std::string_view msg, uint32_t time_ms, std::string_view name) {
    if (name != "") {
        std::cout << "[" << name << "] " << msg;
    }
    else {
        std::cout << msg;
    }
    
    if (time_ms > 0) {
        std::cout << "\n";
        SLEEP(time_ms);
    }
    else {
        std::cin.get();
    }
}

void Sprite::hide() const {
    sprites[this->id].visible = false;
}

void Sprite::show() const {
    sprites[this->id].visible = true;
}

void Sprite::anchor(Anchors anch) const {
    sprites[this->id].anchorType = anch;
}

void Sprite::echo(std::string_view msg, uint32_t time_ms, std::string_view tempName) const {
    if (tempName == "SPRITENAME") {
        std::cout << "[" << sprites[this->id].name << "] " << msg;
    }
    else {
        std::cout << "[" << tempName << "] " << msg;
    }
    
    if (time_ms > 0) {
        std::cout << "\n";
        SLEEP(time_ms);
    }
    else {
        std::cin.get();
    }
}

void Sprite::move(int x, int y, int duration_ms, bool async) const {
    // Todo
}

void Sprite::stop(bool onlyFFWD) const {
    // Todo
}

void Sprite::render() const {
    // Todo
}