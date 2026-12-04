#include "HashTable.hpp"

/* Implementation of open hashtable (as seen in BlackBoard Non-Linear DS document)
 * Notes:
 * Each bucket could theoretically point to a List object (as it's a linked list)
 * we have decided not to do that, mainly for simplicity and flexiblity (if we needed to make
 * changes to the list internal structure, we would have to move the list logic here anyway)
 */

HashTable::HashTable()
{
    for (int i=0; i<B; i++)
    {
        A[i] = nullptr; // Initially, no buckets contain anything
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
    // This hashtable (or dictionary), cannot contain duplicates
    if (!member(pixel))
    {
        int bucket = h(pixel);
        HashNode* newNode = new HashNode(pixel);
        newNode->setNext(A[bucket]); // Insert at beginning of bucket linked-list,
        A[bucket] = newNode;         // as duplicates don't exist, order does not matter
    }
}

bool HashTable::member(RGBPixelXY* pixel)
{
    bool is_member = false;

    int bucket = h(pixel);
    HashNode* current = A[bucket];
    while (current != nullptr && !is_member)
    {
        if (current->getPixel() == pixel)
        {
            is_member = true;
        }
        current = current->getNext();
    }

    return is_member;
}

List* HashTable::findAll(unsigned int key)
{
    /* For stage2 search options (both search in hashtable),
     * it is likely no coincidence that the criteria to search for is the sum
     * of the color components, same as the hash. The modulus means that pixels
     * with the same R,G,B sum will be placed in the same bucket.
     * This method creates a list will all of those elements.
     * The BlackBoard presentation does not include this method (nor similar) in the ADT
     *
     * The parameter may be called "key" as the modulus has not been calculated.
     * Reference: https://en.wikipedia.org/wiki/Hash_table
     */
     unsigned int bucket = key % B;
     List* matching_elements = new List();

     HashNode* curr = A[bucket];
     while (curr != nullptr)
     {
         matching_elements->insertRear(curr->getPixel());
         curr = curr->getNext();
     }

     return matching_elements;
}

void HashTable::remove(RGBPixelXY* pixel)
{
    int bucket = h(pixel);
    HashNode* current = A[bucket];
    HashNode* previous = nullptr;

    bool done = false;
    while (current != nullptr && !done)
    {
        if (current->getPixel() == pixel)
        {
            if (previous == nullptr)
            {
                A[bucket] = current->getNext(); // Element to be removed is at beginning of list
            }
            else
            {
                previous->setNext(current->getNext());
            }

            delete current;
            done = true;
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
