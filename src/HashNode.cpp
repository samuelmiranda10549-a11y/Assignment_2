#include "HashNode.hpp"

HashNode::HashNode(RGBPixelXY* p, HashNode* n)
{
    pixel = p;
    next = n;
}


RGBPixelXY* HashNode::getPixel()
{
    return pixel;
}

HashNode* HashNode::getNext()
{
    return next;
}

void HashNode::setNext(HashNode* n)
{
    next = n;
}

void HashNode::setPixel(RGBPixelXY* p)
{
    pixel = p;
}