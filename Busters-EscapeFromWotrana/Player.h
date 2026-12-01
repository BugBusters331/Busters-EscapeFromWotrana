
#pragma once
#include <iostream>
#include <string>
using namespace std;

class Player {
private:
    string playerName;

    int playerHealth;
    int playerDamage;
    int playerArmor;

    // NPC defeat tracking
    bool defeatedNpc1 = false;
    bool defeatedNpc2 = false;
    bool defeatedNpc3 = false;
    bool defeatedNpc4 = false;
    bool defeatedFinalBoss = false;

public:
    Player();
    Player(string name, int health, int armor, int damage);

    void setPlayerName(string name);
    string getPlayerName();

    // Getters and setters for player stats
    int getPlayerDamage();
    void setPlayerDamage(int damage);

    int getPlayerArmor();
    void setPlayerArmor(int armor);

    // Getters and setters for player health
    int getPlayerHealth();
    void setPlayerHealth(int health);

    // NPC battle results
    void markNpc1Defeated() { defeatedNpc1 = true; }
    void markNpc2Defeated() { defeatedNpc2 = true; }
    void markNpc3Defeated() { defeatedNpc3 = true; }
    void markNpc4Defeated() { defeatedNpc4 = true; }

    bool hasDefeatedNpc1() const { return defeatedNpc1; }
    bool hasDefeatedNpc2() const { return defeatedNpc2; }
    bool hasDefeatedNpc3() const { return defeatedNpc3; }
    bool hasDefeatedNpc4() const { return defeatedNpc4; }

    // Check if all required NPCs have been defeated
    bool hasDefeatedAllNpcs() const {
        return defeatedNpc1 && defeatedNpc2 &&
               defeatedNpc3 && defeatedNpc4;
    }

    // Final boss tracking
    void markFinalBossDefeated() {
        defeatedFinalBoss = true;
    }

    bool hasDefeatedFinalBoss() const {
        return defeatedFinalBoss;
    }
};
