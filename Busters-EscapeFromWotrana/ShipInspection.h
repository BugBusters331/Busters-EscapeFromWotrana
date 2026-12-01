
#pragma once
#include "Player.h"

class ShipInspection {
private:
    int cells;
    int sparks;
    int pipes;
    bool shipRepaired;

    int copperWires;
    int metalScraps;
    int screws;
    int wings;
    bool exteriorRepaired;

public:
    ShipInspection();

    void inspectShip(int speed);
    void inspectExterior(int speed);

    void updateMaterials(int newCells, int newSparks, int newPipes);
    void updateFromPlayer(const Player& player);

    bool hasAllMaterials() const;
    bool isShipRepaired() const;
    void checkAutomaticRepair();

    void updateExteriorMaterials(
        int newCopperWires,
        int newMetalScraps,
        int newScrews
    );

    void updateExteriorFromPlayer(const Player& player);

    bool hasAllExteriorMaterials() const;
    bool isExteriorRepaired() const;
    void checkAutomaticExteriorRepair();

    // Check if interior and exterior are repaired
    bool isFullyRepaired() const;
};
