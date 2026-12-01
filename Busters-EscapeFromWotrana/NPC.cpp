
#include "NPC.h"
#include "PlayerInput.h"
#include <iostream>

using namespace std;

// Wait for the player before continuing
static void continueStory() {
    cout << "\nPress ENTER to continue...";
    PlayerInput::readLine();
}


// LOCATION ENCOUNTERS

bool NPC::encounter(const string& location, Player& player) {

    if (location == "Forest" && !player.hasDefeatedNpc1()) {
        return forestGoblin(player);
    }

    if (location == "Desert" && !player.hasDefeatedNpc3()) {
        return sandySnail(player);
    }

    if (location == "Mountain" && !player.hasDefeatedNpc2()) {
        return sparklingBat(player);
    }

    if (location == "Lake" && !player.hasDefeatedNpc4()) {
        return doubleHeadedLizard(player);
    }

    return true;
}


// FOREST GOBLIN

bool NPC::forestGoblin(Player& player) {

    cout << "\n========== FOREST GOBLIN ==========\n\n";

    cout << "You notice some kind of goblin creature roaming through the forest, "
         << "carrying the battery of your ship.\n";

    cout << "They might be friendly? Or not?\n";

    cout << "You call out to the goblin to see if they'll give you the battery.\n";

    cout << "The creature looks over at you, and suddenly it starts making "
         << "angry screeching sounds.\n";

    cout << "...guess it's not friendly.\n";

    cout << "The forest goblin charges at you and prepares to attack.\n";

    cout << "It's way too fast to outrun, so you'll have to fight!\n";

    continueStory();

    // Enemy name, health, armor, damage
    Enemy goblin("Forest Goblin", 20, 5, 5);

    bool won = battle.startBattle(player, goblin);

    if (!won) {
        return false;
    }

    player.markNpc1Defeated();

    cout << "\nThe goblin collapses to the ground and drops the battery.\n";

    cout << "That battle wasn't so bad, but you get the feeling the rest "
         << "of your ship parts won't be as easy to get.\n";

    cout << "\nREWARD: Ship Battery\n";

    continueStory();

    return true;
}


// SANDY SNAIL

bool NPC::sandySnail(Player& player) {

    cout << "\n========== SANDY SNAIL ==========\n\n";

    cout << "A large snail creature crawls through the desert very slowly.\n";

    cout << "Literally at a snail's pace.\n";

    cout << "Some pipes that fell out of your ship are resting atop "
         << "the snail's shell.\n";

    cout << "You try to sneak up behind it to nab the pipes, "
         << "but the snail notices and attacks you.\n";

    cout << "Its shell is very strong, it'll be hard to land a hit "
         << "on this thing, but luckily it's pretty slow and "
         << "its attacks aren't very strong.\n";

    continueStory();

    Enemy snail("Sandy Snail", 30, 14, 4);

    bool won = battle.startBattle(player, snail);

    if (!won) {
        return false;
    }

    player.markNpc3Defeated();

    cout << "\nThe snail lets out a cry and drops the pipes.\n";

    cout << "You take the pipes to transport to your ship, "
         << "and while you're at it you consider taking "
         << "the snail's shell as well.\n";

    cout << "Could be used for some good armor.\n";

    cout << "\nREWARD: Ship Pipes\n";

    continueStory();

    return true;
}


// SPARKLING BAT

bool NPC::sparklingBat(Player& player) {

    cout << "\n========== SPARKLING BAT ==========\n\n";

    cout << "You notice a small bat creature flying around.\n";

    cout << "This is no normal bat though.\n";

    cout << "It appears to have electricity coursing through its body, "
         << "electrocuting anything it touches.\n";

    cout << "If you could defeat and capture this creature you could "
         << "surely use it to repair your ship's sparks.\n";

    cout << "But you'll have to be careful since this "
         << "creature's attacks will hurt a lot.\n";

    continueStory();

    Enemy bat("Sparkling Bat", 25, 5, 18);

    bool won = battle.startBattle(player, bat);

    if (!won) {
        return false;
    }

    player.markNpc2Defeated();

    cout << "\nThe bat falls to the ground but continues "
         << "to let out electric zaps from its body.\n";

    cout << "You don't know how long that'll keep up, "
         << "so you quickly send it back to the ship "
         << "to transfer the sparks.\n";

    cout << "\nREWARD: Ship Sparks\n";

    continueStory();

    return true;
}

// DOUBLE-HEADED LIZARD

bool NPC::doubleHeadedLizard(Player& player) {

    cout << "\n========== DOUBLE-HEADED LIZARD ==========\n\n";

    cout << "A large and intimidating lizard emerges from the lake.\n";

    cout << "Or... is it 2 lizards?\n";

    cout << "After examining this creature for more than a second "
         << "you notice it has 2 heads attached to a single body.\n";

    cout << "And these 2 heads are holding the wings "
         << "of your ship in their mouths.\n";

    cout << "The lizards try to intimidate you, but you're not scared, "
         << "plus you need those wings, so you stand your ground.\n";

    cout << "One of the heads is using its wing as a shield for defense, "
         << "and the other is swinging its wing around as a weapon.\n";

    cout << "Seems like it's got both a good defense and offense, "
         << "this'll be a tough fight.\n";

    continueStory();

    Enemy lizard("Double-Headed Lizard", 40, 12, 12);

    bool won = battle.startBattle(player, lizard);

    if (!won) {
        return false;
    }

    player.markNpc4Defeated();

    cout << "\nThe double-headed lizard collapses to the ground.\n";

    cout << "Both heads release the wings of your ship.\n";

    cout << "You collect the wings and prepare to return to your ship.\n";

    cout << "\nREWARD: Ship Wings\n";

    continueStory();

    return true;
}
