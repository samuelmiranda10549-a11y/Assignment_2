#include "ListOfHashTables.hpp"

ListOfHashTables::ListOfHashTables()
{
    front = nullptr;
    rear = nullptr;
    var_length = 0;
}

ListOfHashTables::~ListOfHashTables()
{
   makenull();
}

void ListOfHashTables::insertRear(HashTable* table)
{
    ListOfHashTablesNode* newNode = new ListOfHashTablesNode(table);
    if (isEmpty())
    {
        front = newNode;
        rear = newNode;
    }
    else
    {
        rear->setNext(newNode);
        rear = newNode;
    }
    var_length++;
}

bool ListOfHashTables::isEmpty()
{
    return (front == nullptr);
}

HashTable* ListOfHashTables::retrieve(ListOfHashTablesNode* p)
{

}

unsigned int ListOfHashTables::length()
{
    return var_length;
}

void ListOfHashTables::makenull()
{
    while (!isEmpty())
    {
        ListOfHashTablesNode* temp = front;
        front = front->getNext();
        delete temp;
    }
    rear = nullptr;
    var_length = 0;
}