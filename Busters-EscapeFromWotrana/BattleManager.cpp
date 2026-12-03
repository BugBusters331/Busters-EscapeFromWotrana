#include "BattleManager.h"
#include "PlayerInput.h"
#include <iostream>
#include <random>
#include <cstdlib>
#include <algorithm>
#include <cctype>

using namespace std;

namespace {
    bool demoMode = false;
}

void BattleManager::setDemoMode(bool enabled) {
    demoMode = enabled;
}

// CONSOLE DISPLAY HELPERS

void clearBattleScreen() {
    if (demoMode) {
        cout << "\n\n";
        return;
    }

#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void waitForPlayer() {
    cout << "\nPress ENTER to continue...";
    PlayerInput::readLine();
}

// BATTLE MANAGER

BattleManager::BattleManager() {
    player = nullptr;
    enemy = nullptr;
    battleActive = false;
    playerDefending = false;
}

// START BATTLE

bool BattleManager::startBattle(Player& player, Enemy& enemy) {

    this->player = &player;
    this->enemy = &enemy;

    battleActive = true;
    playerDefending = false;

    if (player.getPlayerHealth() <= 0 ||
        enemy.getEnemyHealth() <= 0) {

        battleActive = false;
        this->player = nullptr;
        this->enemy = nullptr;
        return false;
    }

    try {
        runBattle();
    }
    catch (const PlayerInput::EndOfInput&) {

        battleActive = false;
        playerDefending = false;
        this->player = nullptr;
        this->enemy = nullptr;

        throw;
    }

    bool won = enemy.getEnemyHealth() <= 0 &&
               player.getPlayerHealth() > 0;

    battleActive = false;
    playerDefending = false;

    this->player = nullptr;
    this->enemy = nullptr;

    return won;
}

// BATTLE STATUS

bool BattleManager::isBattleActive() {
    return battleActive;
}

// D20 DICE ROLL

int BattleManager::rollD20() {

    static random_device rd;
    static mt19937 generator(rd());

    uniform_int_distribution<int> dice(1, 20);

    return dice(generator);
}

// PLAYER ATTACK

int BattleManager::playerAttack() {

    if (!battleActive || player == nullptr ||
        enemy == nullptr) {

        return 0;
    }

    playerDefending = false;

    int roll = demoMode ? 20 : rollD20();
    int enemyAC = enemy->getEnemyArmor();
    int damage = 0;

    cout << "\n========== YOUR ATTACK ==========\n";
    cout << "D20 Roll: " << roll << endl;

    // Natural 1 always misses

    if (roll == 1) {

        cout << "Critical failure! You missed!\n";
        cout << "Damage Dealt: 0 HP\n";

        return 0;
    }

    // Check if attack hits

    if (roll >= enemyAC || roll == 20) {

        damage = player->getPlayerDamage();

        // Critical hit

        if (roll == 20) {

            damage *= 2;
            cout << "CRITICAL HIT!\n";
        }

        enemy->enemyTakeDamage(damage);

        cout << "You attacked "
             << enemy->getEnemyName() << "!\n";

        cout << "Damage Dealt: "
             << damage << " HP\n";

        if (enemy->getEnemyHealth() <= 0) {

            cout << "\n"
                 << enemy->getEnemyName()
                 << " has been defeated!\n";

            battleActive = false;
        }
    }
    else {

        cout << "Your attack missed!\n";
        cout << "Damage Dealt: 0 HP\n";
    }

    return damage;
}

// PLAYER DEFEND

void BattleManager::playerDefend() {

    if (!battleActive || player == nullptr ||
        enemy == nullptr) {

        return;
    }

    playerDefending = true;

    cout << "\n========== YOUR DEFENSE ==========\n";

    cout << "You prepare yourself for the enemy's attack.\n";

    cout << "Incoming damage will be reduced by 50% "
         << "this round.\n";
}

// ENEMY ATTACK

int BattleManager::enemyAttack() {

    if (!battleActive || player == nullptr ||
        enemy == nullptr) {

        return 0;
    }

    // Defense only lasts for one enemy turn

    bool defending = playerDefending;
    playerDefending = false;

    int roll = demoMode ? 10 : rollD20();
    int playerAC = player->getPlayerArmor();
    int damage = 0;

    cout << "\n========== ENEMY ATTACK ==========\n";

    cout << enemy->getEnemyName()
         << " attacks you!\n";

    cout << "Enemy D20 Roll: "
         << roll << endl;

    // Natural 1 always misses

    if (roll == 1) {

        cout << "The enemy missed!\n";
        cout << "Damage Received: 0 HP\n";

        return 0;
    }

    if (roll >= playerAC || roll == 20) {

        damage = enemy->getEnemyDamage();

        // Critical hit

        if (roll == 20) {

            damage *= 2;
            cout << "ENEMY CRITICAL HIT!\n";
        }

        // Reduce incoming damage when defending

        if (defending) {

            int originalDamage = damage;

            damage = damage / 2 + damage % 2;

            cout << "You blocked part of the attack!\n";

            cout << "Damage Blocked: "
                 << originalDamage - damage
                 << " HP\n";
        }

        int newHealth = max(
            0,
            player->getPlayerHealth() - damage
        );

        player->setPlayerHealth(newHealth);

        cout << "You were hit!\n";

        cout << "Damage Received: "
             << damage << " HP\n";

        if (player->getPlayerHealth() <= 0) {

            cout << "\nYou have been defeated!\n";

            battleActive = false;
        }
    }
    else {

        cout << "You avoided the attack!\n";
        cout << "Damage Received: 0 HP\n";
    }

    return damage;
}

// MAIN BATTLE LOOP

void BattleManager::runBattle() {

    if (!battleActive || player == nullptr ||
        enemy == nullptr) {

        return;
    }

    int round = 1;

    while (battleActive) {

        clearBattleScreen();

        cout << "====================================\n";
        cout << "          BATTLE - ROUND "
             << round << endl;
        cout << "====================================\n";

        if (demoMode) {
            cout << "          PRESENTATION DEMO\n";
            cout << "====================================\n";
        }

        cout << "\nPLAYER HP: "
             << player->getPlayerHealth() << endl;

        cout << enemy->getEnemyName()
             << " HP: "
             << enemy->getEnemyHealth() << endl;

        // Available combat actions

        cout << "\n----------- ACTIONS -----------\n";
        cout << "1. Attack\n";
        cout << "2. Defend\n";

        cout << "\nChoose an action: ";

        string choice = PlayerInput::readLine();

        // Allow uppercase and lowercase input

        for (char& c : choice) {

            c = static_cast<char>(
                tolower(static_cast<unsigned char>(c))
            );
        }

        if (choice == "1" || choice == "attack") {

            playerAttack();
        }
        else if (choice == "2" || choice == "defend") {

            playerDefend();
        }
        else {

            cout << "\nInvalid choice. "
                 << "Enter 1 or 2.\n";

            waitForPlayer();

            continue;
        }

        // Enemy turn

        if (battleActive) {

            enemyAttack();
        }

        cout << "\n========== ROUND SUMMARY ==========\n";

        cout << "Your HP: "
             << player->getPlayerHealth() << endl;

        cout << enemy->getEnemyName()
             << " HP: "
             << enemy->getEnemyHealth() << endl;

        cout << "===================================\n";

        waitForPlayer();

        round++;
    }

    // Battle finished

    clearBattleScreen();

    cout << "\n========== BATTLE ENDED ==========\n";

    if (player->getPlayerHealth() <= 0) {

        cout << "You lost the battle!\n";
    }
    else {

        cout << "You won the battle!\n";
    }

    cout << "\nYour HP: "
         << player->getPlayerHealth() << endl;

    cout << enemy->getEnemyName()
         << " HP: "
         << enemy->getEnemyHealth() << endl;

    waitForPlayer();
}

// ENEMY CLASS IMPLEMENTATION

Enemy::Enemy() {

    enemyName = "Unknown";
    enemyHealth = 100;
    enemyArmor = 10;
    enemyDamage = 20;
}

Enemy::Enemy(string name, int health,
             int armor, int damage) {

    enemyName = name;
    enemyHealth = health;
    enemyArmor = armor;
    enemyDamage = damage;
}

// ENEMY NAME

void Enemy::setEnemyName(string name) {
    enemyName = name;
}

string Enemy::getEnemyName() {
    return enemyName;
}

// ENEMY HEALTH

void Enemy::setEnemyHealth(int health) {
    enemyHealth = health;
}

int Enemy::getEnemyHealth() {
    return enemyHealth;
}

// ENEMY ARMOR

void Enemy::setEnemyArmor(int armor) {
    enemyArmor = armor;
}

int Enemy::getEnemyArmor() {
    return enemyArmor;
}

// ENEMY DAMAGE

int Enemy::getEnemyDamage() {
    return enemyDamage;
}

void Enemy::setEnemyDamage(int damage) {

    if (damage >= 0) {
        enemyDamage = damage;
    }
}

// ENEMY TAKES DAMAGE

void Enemy::enemyTakeDamage(int damage) {

    if (damage <= 0) {
        return;
    }

    enemyHealth -= damage;

    if (enemyHealth < 0) {
        enemyHealth = 0;
    }
}
