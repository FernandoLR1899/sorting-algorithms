#ifndef MENU_H_INCLUDED
#define MENU_H_INCLUDED

#include <iostream>

#include "list.h"

class Menu {
    private:
        void userInterface(List<int>&);
    public:
        Menu(List<int>&);
};

#endif // MENU_H_INCLUDED