#ifndef LISTOFHASHTABLES_HPP
#define LISTOFHASHTABLES_HPP

#include "ListOfHashTablesNode.hpp"

class ListOfHashTables
{
private:
    ListOfHashTablesNode* front;
    ListOfHashTablesNode* rear;
    unsigned int var_length;

public:
    ListOfHashTables();
    ~ListOfHashTables();

    void insertRear(HashTable* table);
    HashTable* retrieve(unsigned int index);
    unsigned int length();
    bool isEmpty();
    void makenull();
};

#endif // LISTOFHASHTABLES_HPP