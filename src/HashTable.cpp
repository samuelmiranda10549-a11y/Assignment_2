#include "HashTable.hpp"

HashTable::HashTable()
{
    for (int i=0; i<B; i++)
    {
        A[i] = nullptr;
    }
}

HashTable::~HashTable()
{
    makenull();
}

int HashTable::h(RGBPixelXY* pixel)
{
    int bucket = ( pixel->getR() + pixel->getG() + pixel->getB()) % B;
    return bucket;
}

void HashTable::insert(RGBPixelXY* pixel)
{
    if (!member(pixel))
    {
        int bucket = h(pixel);
        HashNode* newNode = new HashNode(pixel);
        newNode->setNext(A[bucket]);
        A[bucket] = newNode;
    }
}


bool HashTable::member(RGBPixelXY* pixel)
{
    int bucket = h(pixel);
    HashNode* current = A[bucket];
    while (current != nullptr)
    {
        if (current->getPixel() == pixel)
        {
            return true;
        }
        current = current->getNext();
    }
    return false;
}

void HashTable::remove(RGBPixelXY* pixel)
{
    int bucket = h(pixel);
    HashNode* current = A[bucket];
    HashNode* previous = nullptr;
    while (current != nullptr)
    {
        if (current->getPixel() == pixel)
        {
            if (previous == nullptr)
            {
                A[bucket] = current->getNext();
            }
            else
            {
                previous->setNext(current->getNext());
            }
            delete current;
            return;
        }
        previous = current;
        current = current->getNext();
    }
}

void HashTable::makenull()
{
    for (int i=0; i<B; i++)
    {
        HashNode* current = A[i];
        while (current != nullptr)
        {
            HashNode* tmp_next = current->getNext();
            delete current;
            current = tmp_next;
        }
        A[i] = nullptr;
    }
}