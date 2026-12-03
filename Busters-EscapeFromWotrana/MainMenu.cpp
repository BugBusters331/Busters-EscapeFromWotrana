#include "MainMenu.h"
#include "PlayerInput.h"
#include <iostream>

using namespace std;

void MainMenu::displayMenu()
{
    cout << "*----------------------------------------------*" << endl;
    cout << "|         Bug Busters Studios Presents:        |" << endl;
    cout << "|**************ESCAPE FROM WOTRANA*************|" << endl;
    cout << "|----------------------------------------------|" << endl;
    cout << "|               Press 1 to Start               |" << endl;
    cout << "|            Press 2 for User Manual           |" << endl;
    cout << "|         Press 3 for Presentation Demo        |" << endl;
    cout << "|               Press 4 to Exit                |" << endl;
    cout << "*----------------------------------------------*" << endl;
}

int MainMenu::getuserChoice()
{
    cout << "Enter your choice: ";
    const string choice = PlayerInput::readLine();
    cout << '\n';
    if (choice.size() == 1 && choice[0] >= '1' && choice[0] <= '4') {
        return choice[0] - '0';
    }
    return 0;
}

void MainMenu::displayUserManual()
{
    cout << "*----------------------------------------------*" << endl;
    cout << "|******************USER MANUAL*****************|" << endl;
    cout << "| Escape from Wotrana is a text-based adventure|" << endl;
    cout << "| game where you must venture through various  |" << endl;
    cout << "| regions of the distant planet of Wotrana in  |" << endl;
    cout << "| order to repair your damaged spaceship.      |" << endl;
    cout << "|----------------------------------------------|" << endl;
    cout << "| Defeat enemies and collect the parts needed  |" << endl;
    cout << "| to repair your spaceship and escape Wotrana. |" << endl;
    cout << "|----------------------------------------------|" << endl;
    cout << "|       Press ENTER to return to the menu      |" << endl;
    cout << "*----------------------------------------------*" << endl;
}
