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

            cout << "Invalid choice. Enter 1, 2, 3, or 4.\n";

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
            startDemoMode();
        }
        else if (choice == 4) {

            stopGame();
            return;
        }
        else {
            cout << "Invalid choice. Enter 1, 2, 3, or 4.\n";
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


// PRESENTATION DEMO
void GameManager::displayDemoMenu() {
    cout << "\n============== PRESENTATION DEMO ==============\n";
    cout << "1. Full Highlight Playthrough\n";
    cout << "2. Opening Story\n";
    cout << "3. Crash Landing & Minigame\n";
    cout << "4. Exploration & Combat\n";
    cout << "5. Inventory & Ship Repairs\n";
    cout << "6. Final Boss & Ending\n";
    cout << "7. Return to Main Menu\n";
    cout << "Fast dialogue | Manual combat | Controlled dice\n";
    cout << "Select an option: ";
}

void GameManager::resetDemoPlayer() {
    player = Player("Captain", 100, 15, 12);
    locationManager = LocationManager();
    shipInspection = ShipInspection();
    npc = NPC();
}

void GameManager::demoPause() {
    cout << "\nPress ENTER to continue...";
    PlayerInput::readLine();
}

void GameManager::startDemoMode() {
    demoMode = true;
    storyManager.setDemoMode(true);
    while (true) {
        displayDemoMenu();
        string choice = PlayerInput::readLine();
        if (choice == "7") break;
        if (choice != "1" && choice != "2" && choice != "3" &&
            choice != "4" && choice != "5" && choice != "6") {
            cout << "Invalid choice. Enter 1 through 7.\n";
            continue;
        }
        resetDemoPlayer();
        if (choice == "1") demoFullHighlights();
        else if (choice == "2") demoOpeningStory();
        else if (choice == "3") demoCrashLanding();
        else if (choice == "4") demoExplorationCombat();
        else if (choice == "5") demoShipRepairs();
        else if (choice == "6") demoFinalEnding();
        cout << "\nDemo section complete. Returning to demo menu.\n";
        demoPause();
    }
    storyManager.setDemoMode(false);
    demoMode = false;
    resetDemoPlayer();
}

void GameManager::demoOpeningStory() {
    cout << "\n========== OPENING STORY ==========\n";
    storyManager.demoOpening();
}

void GameManager::demoCrashLanding() {
    cout << "\n========== CRASH LANDING ==========\n";
    storyManager.demoCrashLanding();
    locationManager.displayCurrentLocation(true);
    locationManager.displayAvailableLocations();
}

void GameManager::demoExplorationCombat() {
    cout << "\n========== EXPLORATION & COMBAT ==========\n";
    locationManager.setCurrentLocationIndex(1);
    locationManager.displayCurrentLocation(true);
    shipInspection.inspectExterior(3);
    locationManager.goToLocation("Ship");
    shipInspection.inspectShip(3);
    player.setPlayerHealth(100);
    cout << "\nRested inside the ship. Health: 100/100 HP\n";
    demoPause();
    const string route[] = {"Crash Site", "Forest", "Plains", "Desert",
                            "Plains", "Forest", "River", "Mountain",
                            "River", "Lake"};
    for (const string& destination : route) {
        cout << "\nDemo travel: goto " << destination << '\n';
        locationManager.goToLocation(destination);
        if (!npc.encounter(locationManager.getNameOfLocation(), player)) {
            cout << "\nDemo battle lost. Return to the demo menu to retry.\n";
            return;
        }
        shipInspection.updateFromPlayer(player);
        shipInspection.updateExteriorFromPlayer(player);
        if (destination == "Forest" || destination == "Desert" ||
            destination == "Mountain" || destination == "Lake") {
            displayInventory(player);
        }
    }
}

void GameManager::demoShipRepairs() {
    cout << "\n========== INVENTORY & SHIP REPAIRS ==========\n";
    if (!player.hasDefeatedAllNpcs()) {
        cout << "Demo checkpoint: all four enemy rewards preloaded.\n";
        player.markNpc1Defeated();
        player.markNpc2Defeated();
        if (!player.hasDefeatedNpc3()) {
            player.markNpc3Defeated();
            player.setPlayerArmor(player.getPlayerArmor() + 3);
        }
        player.markNpc4Defeated();
    }
    shipInspection.updateFromPlayer(player);
    shipInspection.updateExteriorFromPlayer(player);
    displayInventory(player);
    // Move back along the real map if coming from the full playthrough.
    if (locationManager.getNameOfLocation() == "Lake") {
        locationManager.goToLocation("River");
        locationManager.goToLocation("Forest");
        locationManager.goToLocation("Crash Site");
    } else {
        locationManager.setCurrentLocationIndex(1);
    }
    shipInspection.inspectExterior(3);
    locationManager.goToLocation("Ship");
    shipInspection.inspectShip(3);
    cout << "\nShip fully repaired: "
         << (shipInspection.isFullyRepaired() ? "YES" : "NO") << '\n';
}

void GameManager::demoFinalEnding() {
    cout << "\n========== FINAL BOSS & ENDING ==========\n";
    if (!player.hasDefeatedAllNpcs()) {
        cout << "Demo checkpoint: all ship parts and armor preloaded.\n";
        player.markNpc1Defeated();
        player.markNpc2Defeated();
        if (!player.hasDefeatedNpc3()) {
            player.markNpc3Defeated();
            player.setPlayerArmor(player.getPlayerArmor() + 3);
        }
        player.markNpc4Defeated();
    }
    shipInspection.updateFromPlayer(player);
    shipInspection.updateExteriorFromPlayer(player);
    if (!shipInspection.isFullyRepaired()) {
        cout << "Ship repair incomplete. Cannot start final battle.\n";
        return;
    }
    if (locationManager.getNameOfLocation() == "Ship") {
        locationManager.goToLocation("Crash Site");
    } else {
        locationManager.setCurrentLocationIndex(1);
    }
    player.setPlayerHealth(100);
    if (!npc.finalBattle(player)) {
        cout << "\nDemo battle lost. Select the ending again to retry.\n";
    }
}

void GameManager::demoFullHighlights() {
    demoOpeningStory();
    demoPause();
    demoCrashLanding();
    demoPause();
    demoExplorationCombat();
    if (!player.hasDefeatedAllNpcs()) return;
    demoPause();
    demoShipRepairs();
    demoPause();
    demoFinalEnding();
}
