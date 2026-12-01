#include "GameManager.h"
#include "PlayerInput.h"
#include <iostream>
#include <string>
#include <limits>
#include <cctype>

using namespace std;

// DISPLAY AVAILABLE COMMANDS

static void displayCommands() {

    cout << "\n========== AVAILABLE COMMANDS ==========\n";

    cout << "goto [location]  - Travel to another location\n";
    cout << "look             - Inspect your current location\n";
    cout << "locations        - View available destinations\n";
    cout << "inspect interior - Inspect the inside of the ship\n";
    cout << "inspect exterior - Inspect the outside of the ship\n";
    cout << "rest             - Recover health inside the ship\n";
    cout << "status           - View your current player stats\n";
    cout << "inventory        - View collected ship parts\n";
    cout << "help             - Display available commands\n";
    cout << "quit             - Exit the game\n";

    cout << "========================================\n";
}

// DISPLAY REPAIR MATERIAL

static void displayMaterial(
    const string& name,
    int required,
    bool collected
) {

    cout << name << ": "
         << (collected ? required : 0)
         << "/" << required;

    if (collected) {
        cout << " - COLLECTED\n";
    }
    else {
        cout << " - MISSING\n";
    }
}

// DISPLAY PLAYER INVENTORY

static void displayInventory(const Player& player) {

    cout << "\n========== INVENTORY ==========\n";

    cout << "\nINTERIOR REPAIR MATERIALS\n";

    displayMaterial(
        "Cells", 4, player.hasDefeatedNpc1()
    );

    displayMaterial(
        "Sparks", 3, player.hasDefeatedNpc2()
    );

    displayMaterial(
        "Pipes", 2, player.hasDefeatedNpc3()
    );

    cout << "\nEXTERIOR REPAIR MATERIALS\n";

    displayMaterial(
        "Copper Wires", 2, player.hasDefeatedNpc1()
    );

    displayMaterial(
        "Metal Scraps", 4, player.hasDefeatedNpc2()
    );

    displayMaterial(
        "Screws", 3, player.hasDefeatedNpc3()
    );

    displayMaterial(
        "Wings", 2, player.hasDefeatedNpc4()
    );

    cout << "\nEQUIPMENT\n";

    if (player.hasDefeatedNpc3()) {

        cout << "Sandy Snail Shell - EQUIPPED\n";
        cout << "Armor Bonus: +3\n";
    }
    else {

        cout << "Standard Armor - EQUIPPED\n";
    }

    cout << "================================\n";
}

// GAME MANAGER

GameManager::GameManager()
    : storyManager(player), isRunning(true) {}

// START GAME

void GameManager::startGame() {

    bool gameStarted = false;

    while (isRunning && !gameStarted) {

        menu.displayMenu();

        int choice = menu.getuserChoice();

        if (!cin) {

            if (cin.eof()) {
                stopGame();
                return;
            }

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Invalid choice. Enter 1, 2, or 3.\n";

            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (choice == 1) {
            gameStarted = true;
        }
        else if (choice == 2) {

            menu.displayUserManual();
            PlayerInput::readLine();
        }
        else if (choice == 3) {

            stopGame();
            return;
        }
        else {
            cout << "Invalid choice. Enter 1, 2, or 3.\n";
        }
    }

    if (!gameStarted) {
        return;
    }

    // Start existing opening story
    storyManager.startStory();

    if (player.getPlayerHealth() <= 0) {
        gameOver();
        return;
    }

    locationManager.displayCurrentLocation(true);
    locationManager.displayAvailableLocations();

    cout << "\nYou can return to your ship and use the rest "
         << "command to recover your health.\n";

    cout << "Type help to view all available commands.\n";

    while (isRunning) {
        updateGame();
    }
}

// UPDATE GAME

void GameManager::updateGame() {

    // Update collected ship repair materials
    shipInspection.updateFromPlayer(player);
    shipInspection.updateExteriorFromPlayer(player);

    string command;

    cout << "\nWhat will you do? ";

    command = PlayerInput::readLine();

    // Convert input to lowercase
    for (char& c : command) {

        c = static_cast<char>(
            tolower(static_cast<unsigned char>(c))
        );
    }

    // Handle empty input
    if (command.empty()) {

        cout << "Enter a command or type help.\n";
        return;
    }

    // Move between locations
    if (command.rfind("goto ", 0) == 0) {

        int previousLocation =
            locationManager.getCurrentLocationIndex();

        locationManager.goToLocation(command.substr(5));

        if (previousLocation !=
            locationManager.getCurrentLocationIndex()) {

            handleEncounter();
        }
    }

    // Handle missing location
    else if (command == "goto") {

        cout << "Enter a destination using goto [location].\n";

        locationManager.displayAvailableLocations();
    }

    // Display current location
    else if (command == "look") {

        locationManager.displayCurrentLocation(true);
    }

    // Display available locations
    else if (command == "locations") {

        locationManager.displayAvailableLocations();
    }

    // Inspect ship exterior
    else if (command == "inspect exterior") {

        if (locationManager.getNameOfLocation() == "Crash Site") {

            shipInspection.inspectExterior(3);
        }
        else {

            cout << "You cannot inspect the spaceship's "
                 << "exterior from this location.\n";
        }
    }

    // Inspect ship interior
    else if (command == "inspect interior") {

        if (locationManager.getNameOfLocation() == "Ship") {

            shipInspection.inspectShip(3);
        }
        else {

            cout << "You must be inside the ship "
                 << "to inspect its interior.\n";
        }
    }

    // Recover player health inside the ship
    else if (command == "rest") {

        if (locationManager.getNameOfLocation() == "Ship") {

            if (player.getPlayerHealth() >= 100) {

                cout << "\nYour health is already full.\n";
            }
            else {

                int previousHealth = player.getPlayerHealth();

                player.setPlayerHealth(100);

                cout << "\nYou take some time to rest "
                     << "inside your spaceship.\n";

                cout << "Health restored: "
                     << 100 - previousHealth << " HP\n";

                cout << "Current Health: "
                     << player.getPlayerHealth()
                     << "/100 HP\n";
            }
        }
        else {

            cout << "\nYou cannot safely rest here.\n";

            cout << "Return to your ship to recover "
                 << "your health.\n";
        }
    }

    // Display player status
    else if (command == "status") {

        cout << "\n========== PLAYER STATUS ==========\n";

        cout << "Name: "
             << player.getPlayerName() << endl;

        cout << "Health: "
             << player.getPlayerHealth()
             << "/100 HP\n";

        cout << "Attack: "
             << player.getPlayerDamage() << endl;

        cout << "Armor: "
             << player.getPlayerArmor() << endl;

        cout << "Location: "
             << locationManager.getNameOfLocation() << endl;

        int enemiesDefeated =
            static_cast<int>(player.hasDefeatedNpc1()) +
            static_cast<int>(player.hasDefeatedNpc2()) +
            static_cast<int>(player.hasDefeatedNpc3()) +
            static_cast<int>(player.hasDefeatedNpc4());

        cout << "Enemies Defeated: "
             << enemiesDefeated << "/4\n";

        cout << "Ship Interior: "
             << (shipInspection.isShipRepaired()
                 ? "REPAIRED" : "DAMAGED")
             << endl;

        cout << "Ship Exterior: "
             << (shipInspection.isExteriorRepaired()
                 ? "REPAIRED" : "DAMAGED")
             << endl;

        cout << "===================================\n";
    }

    // Display player inventory
    else if (command == "inventory") {

        displayInventory(player);
    }

    // Display available commands
    else if (command == "help") {

        displayCommands();
    }

    // Exit game
    else if (command == "quit") {

        stopGame();
    }

    else {

        cout << "Invalid command. Type help to view "
             << "all available commands.\n";
    }
}

// HANDLE NPC ENCOUNTERS

void GameManager::handleEncounter() {

    string location = locationManager.getNameOfLocation();

    bool survived = npc.encounter(location, player);

    // Stop the game if the player loses
    if (!survived) {

        if (!cin) {
            stopGame();
            return;
        }

        gameOver();
        return;
    }

    // Update ship materials after an encounter
    shipInspection.updateFromPlayer(player);
    shipInspection.updateExteriorFromPlayer(player);

    // Remind the player about health recovery
    if (location == "Ship") {

        cout << "\nUse the rest command to recover your health.\n";
    }

    // Notify player when all required parts are collected
    if (player.hasDefeatedAllNpcs() &&
        shipInspection.isFullyRepaired() &&
        !player.hasDefeatedFinalBoss()) {

        if (location != "Crash Site") {

            cout << "\nAll required ship parts have been collected.\n";
            cout << "Return to the Crash Site to escape Wotrana.\n";
        }
    }

    // FINAL BATTLE REQUIREMENTS

    if (location == "Crash Site" &&
        player.hasDefeatedAllNpcs() &&
        shipInspection.isFullyRepaired() &&
        !player.hasDefeatedFinalBoss()) {

        cout << "\nYour spaceship is fully repaired.\n";

        // Prepare the player for the final battle
        player.setPlayerHealth(100);

        bool won = npc.finalBattle(player);

        if (!won) {

            if (!cin) {
                stopGame();
                return;
            }

            gameOver();
            return;
        }

        if (player.hasDefeatedFinalBoss()) {

            stopGame();
            return;
        }
    }
}

// GAME OVER

void GameManager::gameOver() {

    cout << "\n====================================\n";
    cout << "              GAME OVER\n";
    cout << "====================================\n";

    cout << "You failed to escape Wotrana.\n";

    stopGame();
}

// STOP GAME

void GameManager::stopGame() {

    isRunning = false;
}
