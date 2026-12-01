#ifndef HASHNODE_HPP
#define HASHNODE_HPP

#include "RGBPixelXY.hpp"


class HashNode
{
private:
  
    RGBPixelXY* pixel;
    HashNode* next;

public:
    HashNode(RGBPixelXY* p, HashNode* n = nullptr);
    ~HashNode();

    RGBPixelXY* getPixel();
    HashNode* getNext();
    void setNext(HashNode* n);
    void setPixel(RGBPixelXY* p);
};

#endif // HASHNODE_HPP