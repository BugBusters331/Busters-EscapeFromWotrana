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
	exteriorRepaired = false;
}

void ShipInspection::inspectShip(int speed) {
	dialogue first;

	first.printSlow("Scanning ship for any damage...", speed);

	cout << "****************************" << endl;
	cout << "	SHIP INSPECTION REPORT	" << endl;
	cout << "****************************" << endl;

	if (shipRepaired) {
		cout << "   ENGINE STATUS: REPAIRED   " << endl;
	}
	else {
		cout << "   ENGINE STATUS: DAMAGED   " << endl;
	}

	cout << "****************************" << endl;


	cout << "Required Repair Materials:" << endl;
	cout << "Cell: " << cells << "/4";
	cout << (cells >= 4 ? " - COLLECTED" : " - MISSING") << endl;

	cout << "Spark: " << sparks << "/3";
	cout << (sparks >= 3 ? " - COLLECTED" : " - MISSING") << endl;

	cout << "Pipe: " << pipes << "/2";
	cout << (pipes >= 2 ? " - COLLECTED" : " - MISSING") << endl;

}

void ShipInspection::updateMaterials(int newCells, int newSparks, int newPipes) {
	cells = newCells;
	sparks = newSparks;
	pipes = newPipes;

	checkAutomaticRepair();

	//will update collected repair materials
}

void ShipInspection::updateFromPlayer(const Player& player) {
	cells = player.hasDefeatedNpc1() ? 4 : 0;
	sparks = player.hasDefeatedNpc2() ? 3 : 0;
	pipes = player.hasDefeatedNpc3() ? 2 : 0;

	checkAutomaticRepair();
}

bool ShipInspection::hasAllMaterials() const {
	return cells >= 4 && sparks >= 3 && pipes >= 2;
}

bool ShipInspection::isShipRepaired() const {
	return shipRepaired;
}

void ShipInspection::checkAutomaticRepair() {
	if (hasAllMaterials() && !shipRepaired) {
		shipRepaired = true;

		cout << "All interior repair materials collected!" << endl;
		cout << "Your spaceship's interior has been automatically repaired." << endl;
	}
}


void ShipInspection::inspectExterior(int speed) {
	dialogue first;

	first.printSlow("Scanning ship exterior for damage...", speed);

	cout << "*********************************" << endl;
	cout << "	SHIP EXTERIOR DAMAGE REPORT" << endl;
	cout << "*********************************" << endl;

	if (exteriorRepaired) {
		cout << "       EXTERIOR STATUS: REPAIRED" << endl;
	}
	else {
		cout << "     ANTENNA STATUS: DAMAGED" << endl;
		cout << "       WING STATUS: DAMAGED" << endl;
		cout << "      DOOR STATUS: DAMAGED" << endl;
	}

	cout << "*********************************" << endl;

	cout << "Required Repair Materials:" << endl;

	cout << "Copper Wires: " << copperWires << "/2";
	cout << (copperWires >= 2 ? " - COLLECTED" : " - MISSING") << endl;

	cout << "Metal Scraps: " << metalScraps << "/4";
	cout << (metalScraps >= 4 ? " - COLLECTED" : " - MISSING") << endl;
	
	cout << "Screws: " << screws << "/3";
	cout << (screws >= 3 ? " - COLLECTED" : " - MISSING") << endl;
}

void ShipInspection::updateExteriorMaterials(int newCopperWires, int newMetalScraps, int newScrews) {
	copperWires = newCopperWires;
	metalScraps = newMetalScraps;
	screws = newScrews;

	checkAutomaticExteriorRepair();
}

void ShipInspection::updateExteriorFromPlayer(const Player& player) {
	copperWires = player.hasDefeatedNpc1() ? 2 : 0;
	metalScraps = player.hasDefeatedNpc2() ? 4 : 0;
	screws = player.hasDefeatedNpc3() ? 3 : 0;

	checkAutomaticExteriorRepair();
}

bool ShipInspection::hasAllExteriorMaterials() const {
	return copperWires >= 2 && metalScraps >= 4 && screws >= 3;
}

bool ShipInspection::isExteriorRepaired() const {
	return exteriorRepaired;
}

void ShipInspection::checkAutomaticExteriorRepair() {
	if (hasAllExteriorMaterials() && !exteriorRepaired) {
		exteriorRepaired = true;

		cout << "All exterior repair materials collected!" << endl;
		cout << "Your spaceship's exterior has been automatically repaired." << endl;
	}
}
