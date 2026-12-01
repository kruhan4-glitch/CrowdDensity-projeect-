
#ifndef GUEST_H
#define GUEST_H

#include <string>

constexpr int MAX = 100;

class Guest
{
public:
    int ID;
    std::string name;
    bool entered;
    bool inside;

    Guest()
    {
        ID = 0;
        name = "";
        entered = false;
        inside = false;
    }

    Guest(int id, const std::string& n)
    {
        ID = id;
        name = n;
        entered = false;
        inside = false;
    }
};

#endif
