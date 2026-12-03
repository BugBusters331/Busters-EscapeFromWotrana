#pragma once

#include <string>
#include "Player.h"

using namespace std;

class Enemy {
private:
    string enemyName;
    int enemyHealth;
    int enemyArmor;
    int enemyDamage;

public:
    Enemy();
    Enemy(string name, int health, int armor, int damage);

    void setEnemyName(string name);
    string getEnemyName();

    void setEnemyHealth(int health);
    int getEnemyHealth();

    void setEnemyArmor(int armor);
    int getEnemyArmor();

    void enemyTakeDamage(int damage);

    int getEnemyDamage();
    void setEnemyDamage(int damage);
};

class BattleManager {
private:
    Player* player;
    Enemy* enemy;
    bool battleActive;
    bool playerDefending;

public:
    BattleManager();

    static void setDemoMode(bool enabled);

    bool startBattle(Player& player, Enemy& enemy);

    bool isBattleActive();

    void runBattle();

    int rollD20();
    int playerAttack();
    int enemyAttack();

    void playerDefend();
};
