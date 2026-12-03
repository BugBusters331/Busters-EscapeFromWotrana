
#include "ShipInspection.h"
#include "StoryManager.h"
#include <iostream>

using namespace std;

ShipInspection::ShipInspection() {
    cells = 0;
    sparks = 0;
    pipes = 0;
    shipRepaired = false;

    copperWires = 0;
    metalScraps = 0;
    screws = 0;
    wings = 0;
    exteriorRepaired = false;
}


// INTERIOR SHIP INSPECTION

void ShipInspection::inspectShip(int speed) {
    dialogue first;

    first.printSlow("Scanning ship for any damage...", speed);

    cout << "*********************************\n";
    cout << "     SHIP INSPECTION REPORT\n";
    cout << "*********************************\n";

    if (shipRepaired) {
        cout << "ENGINE STATUS: REPAIRED\n";
    }
    else {
        cout << "ENGINE STATUS: DAMAGED\n";
    }

    cout << "*********************************\n";
    cout << "Required Repair Materials:\n";

    cout << "Cell: " << cells << "/4";
    cout << (cells >= 4 ? " - COLLECTED" : " - MISSING") << endl;

    cout << "Spark: " << sparks << "/3";
    cout << (sparks >= 3 ? " - COLLECTED" : " - MISSING") << endl;

    cout << "Pipe: " << pipes << "/2";
    cout << (pipes >= 2 ? " - COLLECTED" : " - MISSING") << endl;
}


// INTERIOR MATERIAL TRACKING

void ShipInspection::updateMaterials(
    int newCells,
    int newSparks,
    int newPipes
) {
    cells = newCells;
    sparks = newSparks;
    pipes = newPipes;

    checkAutomaticRepair();
}

void ShipInspection::updateFromPlayer(const Player& player) {

    // Forest Goblin
    cells = player.hasDefeatedNpc1() ? 4 : 0;

    // Sparkling Bat
    sparks = player.hasDefeatedNpc2() ? 3 : 0;

    // Sandy Snail
    pipes = player.hasDefeatedNpc3() ? 2 : 0;

    checkAutomaticRepair();
}

bool ShipInspection::hasAllMaterials() const {
    return cells >= 4 &&
           sparks >= 3 &&
           pipes >= 2;
}

bool ShipInspection::isShipRepaired() const {
    return shipRepaired;
}

void ShipInspection::checkAutomaticRepair() {

    if (hasAllMaterials() && !shipRepaired) {

        shipRepaired = true;

        cout << "\nAll interior repair materials collected!\n";
        cout << "Your spaceship's interior has been "
             << "automatically repaired.\n";
    }
    else if (!hasAllMaterials()) {
        shipRepaired = false;
    }
}


// EXTERIOR SHIP INSPECTION

void ShipInspection::inspectExterior(int speed) {
    dialogue first;

    first.printSlow("Scanning ship exterior for damage...", speed);

    cout << "*********************************\n";
    cout << "    SHIP EXTERIOR DAMAGE REPORT\n";
    cout << "*********************************\n";

    if (exteriorRepaired) {
        cout << "EXTERIOR STATUS: REPAIRED\n";
    }
    else {
        cout << "EXTERIOR STATUS: DAMAGED\n";

        cout << "ANTENNA STATUS: "
             << (copperWires >= 2 ? "REPAIRED" : "DAMAGED")
             << endl;

        cout << "WING STATUS: "
             << (metalScraps >= 4 && wings >= 2
                 ? "REPAIRED" : "DAMAGED")
             << endl;

        cout << "DOOR STATUS: "
             << (screws >= 3 ? "REPAIRED" : "DAMAGED")
             << endl;
    }

    cout << "*********************************\n";
    cout << "Required Repair Materials:\n";

    cout << "Copper Wires: " << copperWires << "/2";
    cout << (copperWires >= 2 ? " - COLLECTED" : " - MISSING")
         << endl;

    cout << "Metal Scraps: " << metalScraps << "/4";
    cout << (metalScraps >= 4 ? " - COLLECTED" : " - MISSING")
         << endl;

    cout << "Screws: " << screws << "/3";
    cout << (screws >= 3 ? " - COLLECTED" : " - MISSING")
         << endl;

    cout << "Wings: " << wings << "/2";
    cout << (wings >= 2 ? " - COLLECTED" : " - MISSING")
         << endl;
}


// EXTERIOR MATERIAL TRACKING

void ShipInspection::updateExteriorMaterials(
    int newCopperWires,
    int newMetalScraps,
    int newScrews
) {
    copperWires = newCopperWires;
    metalScraps = newMetalScraps;
    screws = newScrews;

    checkAutomaticExteriorRepair();
}

void ShipInspection::updateExteriorFromPlayer(
    const Player& player
) {

    copperWires = player.hasDefeatedNpc1() ? 2 : 0;
    metalScraps = player.hasDefeatedNpc2() ? 4 : 0;
    screws = player.hasDefeatedNpc3() ? 3 : 0;

    // Double-Headed Lizard
    wings = player.hasDefeatedNpc4() ? 2 : 0;

    checkAutomaticExteriorRepair();
}

bool ShipInspection::hasAllExteriorMaterials() const {
    return copperWires >= 2 &&
           metalScraps >= 4 &&
           screws >= 3 &&
           wings >= 2;
}

bool ShipInspection::isExteriorRepaired() const {
    return exteriorRepaired;
}

void ShipInspection::checkAutomaticExteriorRepair() {

    if (hasAllExteriorMaterials() && !exteriorRepaired) {

        exteriorRepaired = true;

        cout << "\nAll exterior repair materials collected!\n";
        cout << "Your spaceship's exterior has been "
             << "automatically repaired.\n";
    }
    else if (!hasAllExteriorMaterials()) {
        exteriorRepaired = false;
    }
}


// COMPLETE SHIP REPAIR STATUS

bool ShipInspection::isFullyRepaired() const {
    return shipRepaired && exteriorRepaired;
}