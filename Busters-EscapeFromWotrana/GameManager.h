#pragma once

#include "Player.h"
#include "Chunks.h"
#include "LocationManager.h"
#include "StoryManager.h"
#include "MainMenu.h"
#include "ShipInspection.h"
#include "NPC.h"

class GameManager {
private:
    Player player;
    StoryManager storyManager;
    LocationManager locationManager;
    ShipInspection shipInspection;
    MainMenu menu;
    Chunks currentChunk;
    NPC npc;

    bool isRunning;
    bool demoMode = false;

    // Normal gameplay
    void handleEncounter();
    void gameOver();

    // Presentation Demo Mode
    void displayDemoMenu();
    void startDemoMode();
    void resetDemoPlayer();
    void demoPause();

    // Individual demo sections
    void demoFullHighlights();
    void demoOpeningStory();
    void demoCrashLanding();
    void demoExplorationCombat();
    void demoShipRepairs();
    void demoFinalEnding();

public:
    GameManager();

    void startGame();
    void updateGame();
    void drawGame();
    void attemptMove(int newX, int newY);
    void changeChunk();
    void stopGame();
};
