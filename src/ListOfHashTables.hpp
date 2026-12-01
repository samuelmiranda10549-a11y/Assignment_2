#ifndef LISTOFHASHTABLES_HPP
#define LISTOFHASHTABLES_HPP

#include "ListOfHashTablesNode.hpp"

class ListOfHashTables
{
private:
    ListOfHashTablesNode* front;
    ListOfHashTablesNode* rear;

public:
    ListOfHashTables();
    ~ListOfHashTables();

    void insertRowRear(HashTable* table);
    HashTable* retrieveTable(ListOfHashTablesNode* node);
    int size();
};

#endif // LISTOFHASHTABLES_HPP