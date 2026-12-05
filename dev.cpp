#include "core.hpp"

int main() {
    // Stage Setup
    //auto bg = STAGE_SET("bg_classroom.png");
    //bg.render();

    // Character Definitions
    auto bob = SPRITE_SET("Bob", "bob_neutral.png", 200, 0);
    auto alice = SPRITE_SET("Alice", "alice_surprised.png", -200, 0);
    auto mc = SPRITE_SET("Sigma", "", 0, 0);

    // Initial Positions & Anchors
    bob.anchor(Anchors::BOTTOMCENTER);
    alice.anchor(Anchors::BOTTOMCENTER);

    // Scene Opening
    bob.render();
    bob.move(-150, 0, 1000); // Smooth entrance slide
    bob.echo("Hey, did you double-check the project build before submitting?");

    alice.render();
    alice.echo("Wait... we were supposed to submit it today?!");

    bob.echo("Yeah, the deadline was ten minutes ago. Tell me you didn't forget.");

    alice.echo("I thought we had until midnight! I still have three scenes left to write!");

    ECHO_NS("[Alice frantically checks her phone while Bob sighs]", 1500, "Narrator");

    mc.echo("Don't worry, I compiled the whole script into binary right before class started.");

    bob.echo("Wait, seriously? You got the whole C++ framework running already?");

    alice.echo("You're a lifesaver! I promise I'll actually finish the dialogue next time!");

    mc.echo("Just buy me coffee later and we're even.");

    ECHO_NS("[The tension in the room clears as everyone relaxes]");

    // Scene Exit
    alice.move(-500, 0, 1000, true); // Slide off-screen asynchronously
    bob.move(500, 0, 1000, true);
    SLEEP(1000);
    
    KILL();
}