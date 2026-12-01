#ifndef LISTOFHASHTABLESNODE_HPP
#define LISTOFHASHTABLESNODE_HPP

#include "HashTable.hpp"

class ListOfHashTablesNode
{
private:
    HashTable* table;
    ListOfHashTablesNode* next;

public:
    ListOfHashTablesNode(HashTable* t);
    ~ListOfHashTablesNode();

    HashTable* getTable();
    ListOfHashTablesNode* getNext();
    void setNext(ListOfHashTablesNode* n);
};

#endif // LISTOFHASHTABLESNODE_HPP