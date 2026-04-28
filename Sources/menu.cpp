#include "menu.h"

#include <random>
#include <chrono>
#include <functional>

using namespace std;

Menu::Menu(List<int> &myList) {
    userInterface(myList);
}

void Menu::userInterface(List<int> &myList) {
    default_random_engine generator(chrono::system_clock::now().time_since_epoch().count());
    uniform_int_distribution<int> distribution(1, 9999);
    auto dice = bind(distribution, generator);

    int value;

    while(!myList.isFull()) {
        value = dice();
        myList.insertElement(myList.getLastPosition(), value);
    }

    cout << endl << endl;

    cout << "List contents..." << endl;
    cout << myList.toString();

    cout << endl << endl;

    cout << "Sorting list..." << endl;
    //myList.bubbleSort();
    //myList.enhancedBubbleSort();
    //myList.insertSort();
    //myList.selectSort();
    //myList.shellSort();
    
    //myList.mergeSort();
    myList.quickSort();

    cout << myList.toString();

    cout << endl << endl;
}