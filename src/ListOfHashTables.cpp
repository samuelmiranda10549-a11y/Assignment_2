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

HashTable* ListOfHashTables::retrieve(unsigned int index)
{
    /* Index is assumed to be less than length() (otherwise, a null pointer will be dereferenced)
     * I believe retrieve() should take an index rather than a position, because this
     * would break abstraction somewhat (the users of the DS do not need to know it's a linked-list with nodes)
     * It's also convenient to use a numeric index, as this DS (per the requirements) will be accessed in a loop
     */
    ListOfHashTablesNode* curr = front;

    for (unsigned int i = 0; i < index; i++)
    {
        curr = curr->getNext();
    }

    return curr->getTable();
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