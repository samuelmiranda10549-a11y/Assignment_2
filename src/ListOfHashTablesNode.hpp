#ifndef LISTOFHASHTABLESNODE_HPP
#define LISTOFHASHTABLESNODE_HPP

#include "HashTable.hpp"
// This class represents a node in a linked list of hash tables. Each node contains a pointer to a hash table and a pointer to the next node in the list

class ListOfHashTablesNode
{
private:
    HashTable* table;  //it was possible to create another hash table to modify the number of buckets,
                        //but i have decided to keep simple the maintenance of the code, so buckets are always 769,
                        //this can mean that in structure C, each hashtable will have less pixels and go very fast O(1)
                        //but it also can consume a lot of memory even if the number of pixels is small
    ListOfHashTablesNode* next;  
    
public:
    ListOfHashTablesNode(HashTable* t);
    ~ListOfHashTablesNode();

    HashTable* getTable();
    ListOfHashTablesNode* getNext();
    void setNext(ListOfHashTablesNode* n);
};

#endif // LISTOFHASHTABLESNODE_HPP