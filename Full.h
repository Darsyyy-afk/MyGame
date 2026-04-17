#pragma once
#include "Meteor.h"
class Full :
    public meteor
{
public:
    Full(String name, int x, int y);
    ~Full();


    virtual void restart();

private:

    using meteor::animathion; 

};