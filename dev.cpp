#include "core.hpp"

int main() {
    auto bob = SPRITE_SET("Bob", "bob-1.png", 200, 0);
    auto mc = SPRITE_SET("Sigma", "", 0, 0);
    bob.anchor(Anchors::BOTTOMCENTER);
    bob.render();
    bob.move(-280, 0, 1500, true);
    SLEEP(200);
    bob.echo("Hello! I am bob!", 500);
    ECHO_NS("[Bob smiles at you]", 2000, "Narrator");
    ECHO_NS("[Why is he smiling at me like that?]");
    mc.echo("Uhh... hey.");
    ECHO_NS("[The wind blows across the classroom]", 2000, "Narrator");
    KILL();
}