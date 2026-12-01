#ifndef MENU_HPP
#define MENU_HPP

#include "ConsoleIO.hpp"

class Menu
{
    ConsoleIO* con;

public:
    Menu();
    ~Menu();

    void showMenu();
    int getSelection();
};

#endif // MENU_HPP
