#ifndef LISTOFHASHTABLES_HPP
#define LISTOFHASHTABLES_HPP

#include "ListOfHashTablesNode.hpp"

class ListOfHashTables
{
private:
    ListOfHashTablesNode* front;
    ListOfHashTablesNode* rear;  // pointer to the last node to get it faster when inserting at the end of the list
    unsigned int var_length;  //length of the list, since we don't want to traverse the list to get the length every time we need it

public:
    ListOfHashTables();
    ~ListOfHashTables();

    void insertRear(HashTable* table);
    bool isEmpty(); 
    HashTable* retrieve(ListOfHashTablesNode* p);
    unsigned int length();
    bool isEmpty();
    void makenull();
};

#endif // LISTOFHASHTABLES_HPP