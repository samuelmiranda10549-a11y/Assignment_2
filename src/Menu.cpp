#include "Menu.hpp"

Menu::Menu()
{
    con = new ConsoleIO();
}

Menu::~Menu()
{
    delete con;
}

void Menu::showMenu()
{
    con->printString("-- MENU --\n");
    con->printString("1. Search\n");
    con->printString("2. Search in C\n");
    con->printString("3. Other\n");
    con->printString("4. Exit\n");
}

int Menu::getSelection()
{
    con->printString("Enter option: ");
    return con->readInt();
}
