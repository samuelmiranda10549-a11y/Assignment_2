#ifndef HASHTABLE_HPP
#define HASHTABLE_HPP

#include "HashNode.hpp"
#include "List.hpp"

class HashTable
{
private:

    static const int B = 769; /* Since R, G, and B each range from 0 to 255, the hash key (R + G + B) is bounded between 0 and 765 (766 possible values).
                               * 769 is the smallest prime number greater than 765, preventing modulo collisions between distinct sums
                               *
                               * https://stackoverflow.com/questions/1145217/why-should-hash-functions-use-a-prime-number-modulus
                               * Using a prime number of buckets makes the distribution of elements more even, because pixel sums that share
                               * a common factor will be hashed into different buckets, if they had a common factor with the hash table size,
                               * they would be hashed in the same buckets, reducing performance
                               */
    HashNode* A[B]; // array of buckets

    int h(RGBPixelXY* pixel); // hash function
public:
    HashTable();
    ~HashTable();

    void makenull();
    void insert(RGBPixelXY* pixel);
    bool member(RGBPixelXY* pixel);
    List* findAll(unsigned int key);
    void remove(RGBPixelXY* pixel);
};

#endif // HASHTABLE_HPP