#pragma once
#include "Player.h"

class ShipInspection{
private:
	int cells;
	int sparks;
	int pipes;
	bool shipRepaired;


public:
	ShipInspection();

	void inspectShip(int speed);
	void updateMaterials(int newCells, int newSparks, int newPipes);

	void inspectExterior(int speed);


	void updateFromPlayer(const Player& player);

	bool hasAllMaterials() const;
	bool isShipRepaired() const;

	void checkAutomaticRepair();

};

