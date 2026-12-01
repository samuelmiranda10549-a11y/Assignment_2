#include "ListOfHashTablesNode.hpp"

ListOfHashTablesNode::ListOfHashTablesNode(HashTable* t)
{
    table = t;
    next = nullptr;
}

ListOfHashTablesNode::~ListOfHashTablesNode()
{
    delete table;
}

HashTable* ListOfHashTablesNode::getTable()
{
    return table;
}

ListOfHashTablesNode* ListOfHashTablesNode::getNext()
{
    return next;
}

void ListOfHashTablesNode::setNext(ListOfHashTablesNode* n)
{
    next = n;
}   

