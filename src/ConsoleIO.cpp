#include "ConsoleIO.hpp"
#include <iostream>

ConsoleIO::ConsoleIO()
{
}

ConsoleIO::~ConsoleIO()
{
}

void ConsoleIO::printString(std::string str)
{
    std::cout << str;
}

std::string ConsoleIO::readString()
{
    std::string str;
    std::cin >> str;

    return str;
}

int ConsoleIO::readInt()
{
    // https://www.learncpp.com/cpp-tutorial/stdcin-and-handling-invalid-input/
    int read_int;
    std::cin >> read_int;

    if (std::cin.fail())
    {
        read_int = -1;
        std::cin.clear();
    }

    return read_int;
}
