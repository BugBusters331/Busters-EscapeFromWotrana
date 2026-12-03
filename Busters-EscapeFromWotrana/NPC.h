#pragma once

#include <string>
#include "Player.h"
#include "BattleManager.h"

class NPC {
private:
    BattleManager battle;

    bool forestGoblin(Player& player);
    bool sandySnail(Player& player);
    bool sparklingBat(Player& player);
    bool doubleHeadedLizard(Player& player);

public:
    bool encounter(const std::string& location, Player& player);
    bool finalBattle(Player& player);
};
