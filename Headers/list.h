#ifndef LIST_H_INCLUDED
#define LIST_H_INCLUDED

#include <cstdlib>
#include <iostream>
#include <string>

#include "listexception.h"

template <class T, int ARRAYSIZE = 10>
class List {
    private:
        T data[ARRAYSIZE];
        int last;

        bool isValidPosition(const int&);
        void copyAll(const List<T, ARRAYSIZE>&);

        void swap(T&, T&);

        void quickSort(const int&, const int&);
        void mergeSort(const int&, const int&);

    public:
        List();
        List(const List<T, ARRAYSIZE>&);
        
        bool isEmpty();
        bool isFull();

        void insertElement(const int&, const T&);
        void deleteElement(const int&);
        
        int getFirstPosition();
        int getLastPosition();
        int getPreviousPosition(const int&);
        int getNextPosition(const int&);

        T getElement(const int&);

        int linearSearch(const T&);
        int binarySearch(const T&);

        void bubbleSort();
        void enhancedBubbleSort();
        void insertSort();
        void selectSort();
        void shellSort();

        void quickSort();
        void mergeSort();

        std::string toString();

        void deleteAll();

        List<T, ARRAYSIZE>& operator = (const List<T, ARRAYSIZE>&);
};

using namespace std;

// Private

template <class T, int ARRAYSIZE>
void List<T, ARRAYSIZE>::copyAll(const List<T, ARRAYSIZE>& l) {
    int i(0);
    while(i <= l.last) {
        data[i] = l.data[i];
        i++;
    }
    last = l.last;
}

template <class T, int ARRAYSIZE>
bool List<T, ARRAYSIZE>::isValidPosition(const int& pos) {
    return pos >= 0 and pos <= last;
}

// Public

template <class T, int ARRAYSIZE>
List<T, ARRAYSIZE>::List() : last(-1) {}

template <class T, int ARRAYSIZE>
List<T, ARRAYSIZE>::List(const List<T, ARRAYSIZE>& l) {
    copyAll(l);
}

template <class T, int ARRAYSIZE>
bool List<T, ARRAYSIZE>::isEmpty() {
    return last == -1;
}

template <class T, int ARRAYSIZE>
bool List<T, ARRAYSIZE>::isFull() {
    return last == ARRAYSIZE - 1;
}

template <class T, int ARRAYSIZE>
void List<T, ARRAYSIZE>::insertElement(const int& pos, const T& e) {
    if(isFull()) {
        throw ListException("[insertElement] The list is full; no more elements can be inserted.");
    }

    if(pos != -1 and !isValidPosition(pos)) {
        throw ListException("[insertElement] The position is invalid.");
    }

    int i(last);
    while(i > pos) {
        data[i + 1] = data[i];
        i--;
    }

    data[pos + 1] = e;
    last++;
}

template <class T, int ARRAYSIZE>
void List<T, ARRAYSIZE>::deleteElement(const int& pos) {
    if(!isValidPosition(pos)) {
        throw ListException("[deleteElement] The position is invalid.");
    }

    int i(last);
    while(i < last) {
        data[i] = data[i + 1];
        i++;
    }

    last--;
}

template <class T, int ARRAYSIZE>
int List<T, ARRAYSIZE>::getFirstPosition() {
    if(isEmpty()) {
        return -1;
    }

    return 0;
}

template <class T, int ARRAYSIZE>
int List<T, ARRAYSIZE>::getLastPosition() {
    return last;
}

template <class T, int ARRAYSIZE>
int List<T, ARRAYSIZE>::getPreviousPosition(const int& pos) {
    if(pos == getFirstPosition() or !isValidPosition(pos)) {
        return -1;
    }

    return pos - 1;
}

template <class T, int ARRAYSIZE>
int List<T, ARRAYSIZE>::getNextPosition(const int& pos) {
    if(pos == getLastPosition() or !isValidPosition(pos)) {
        return -1;
    }

    return pos + 1;
}

template <class T, int ARRAYSIZE>
T List<T, ARRAYSIZE>::getElement(const int& pos) {
    if(!isValidPosition(pos)) {
        throw ListException("[getElement] The position is invalid.");
    }

    return data[pos];
}

template <class T, int ARRAYSIZE>
int List<T, ARRAYSIZE>::linearSearch(const T& e) {
    int i(0);

    while(i <= last) {
        if(data[i] == e) {
            return i;
        }

        i++;
    }

    return -1;
}

template <class T, int ARRAYSIZE>
int List<T, ARRAYSIZE>::binarySearch(const T& e) {
    int i(0), j(last), m;

    while(i <= j) {
        m = (i + j) / 2;
        // m = i + ((j - i) / 2);

        if(data[m] == e) {
            return m;
        }

        if(e < data[m]) {
            j = m - 1;
        } else {
            i = m + 1;
        }
    }

    return -1;
}

template <class T, int ARRAYSIZE>
void List<T, ARRAYSIZE>::swap(T& a, T& b) {
    T aux(a);

    a = b;
    b = aux;
}

template <class T, int ARRAYSIZE>
void List<T, ARRAYSIZE>::bubbleSort() {
    int rightBoundary = last;
    int pos;

    while (rightBoundary > 0) {
        pos = 0;

        while (pos < rightBoundary) {
            if (data[pos] > data[pos + 1]) {
                swap(data[pos], data[pos + 1]);
            }
            pos++;
        }

        rightBoundary--;
    }
}

template <class T, int ARRAYSIZE>
void List<T, ARRAYSIZE>::enhancedBubbleSort() {
    int rightBoundary = last;
    int pos;
    bool swapped;

    do {
        swapped = false;
        pos = 0;

        while (pos < rightBoundary) {
            if (data[pos] > data[pos + 1]) {
                swap(data[pos], data[pos + 1]);
                swapped = true;
            }
            pos++;
        }

        rightBoundary--;

    } while (swapped);
}

template <class T, int ARRAYSIZE>
void List<T, ARRAYSIZE>::insertSort() {
    int pos = 1;
    int insertPos;
    T value;

    while (pos <= last) {
        value = data[pos];
        insertPos = pos;

        while (insertPos > 0 && value < data[insertPos - 1]) {
            data[insertPos] = data[insertPos - 1];
            insertPos--;
        }

        if(pos != insertPos) { 
            data[insertPos] = value; 
        }

        pos++;
    }
}

template <class T, int ARRAYSIZE>
void List<T, ARRAYSIZE>::selectSort() {
    int startPos = 0;
    int searchPos;
    int minPos;

    while (startPos < last) {
        minPos = startPos;
        searchPos = startPos + 1;

        while (searchPos <= last) {
            if (data[searchPos] < data[minPos]) {
                minPos = searchPos;
            }
            searchPos++;
        }

        if (minPos != startPos) {
            swap(data[startPos], data[minPos]);
        }

        startPos++;
    }
}

template <class T, int ARRAYSIZE>
void List<T, ARRAYSIZE>::shellSort() {
    int gap((last + 1) / 2);
    int currentPos;
    int comparePos;

    while(gap > 0) {
        currentPos = gap;

        while(currentPos <= last) {
            comparePos = currentPos;

            while(comparePos >= gap && data[comparePos - gap] > data[comparePos]) {
                swap(data[comparePos - gap], data[comparePos]);
                comparePos -= gap;
            }

            currentPos++;
        }

        gap /= 2;
    }
}

template <class T, int ARRAYSIZE>
void List<T, ARRAYSIZE>::quickSort() {
    quickSort(0, last);
}

template <class T, int ARRAYSIZE>
void List<T, ARRAYSIZE>::quickSort(const int& leftEdge, const int& rightEdge) {
    if(leftEdge >= rightEdge) {
        return;
    }

    int i(leftEdge), j(rightEdge);

    while(i < j) {
        while(i < j and data[i] <= data[rightEdge]) {
            i++;
        }
        while(i < j and data[j] >= data[rightEdge]) {
            j--;
        }

        if(i != j) {
            swap(data[i], data[j]);
        }
    }

    if(i != rightEdge) {
        swap(data[i], data[rightEdge]);
    }

    quickSort(leftEdge, i - 1);
    quickSort(i + 1, rightEdge);
}

template <class T, int ARRAYSIZE>
void List<T, ARRAYSIZE>::mergeSort() {
    mergeSort(0, last);
}

template <class T, int ARRAYSIZE>
void List<T, ARRAYSIZE>::mergeSort(const int& leftEdge, const int& rightEdge) {
    if(leftEdge >= rightEdge) {
        return;
    }

    int m((leftEdge + rightEdge) / 2);

    mergeSort(leftEdge, m);
    mergeSort(m + 1, rightEdge);

    static T aux[ARRAYSIZE];
    for(int n = leftEdge; n <= rightEdge; n++) {
        aux[n] = data[n];
    }

    int i(leftEdge), j(m + 1), x(leftEdge);
    
    while(i <= m and j <= rightEdge) {
        while(i <= m and aux[i] <= aux[j]) {
            data[x++] = aux[i++];
        }

        if(i <= m) {
            while(j <= rightEdge and aux[j] <= aux[i]) {
                data[x++] = aux[j++];
            }
        }
    }

    while(i <= m) {
        data[x++] = aux[i++];
    }

    while(j <= rightEdge) {
        data[x++] = aux[j++];
    }
}

template <class T, int ARRAYSIZE>
string List<T, ARRAYSIZE>::toString() {
    string result;
    int i(0);

    while(i <= last) {
        result += to_string(data[i]) + "\n";
        i++;
    }

    return result;
}

template <class T, int ARRAYSIZE>
void List<T, ARRAYSIZE>::deleteAll() {
    last = -1;
}

template <class T, int ARRAYSIZE>
List<T, ARRAYSIZE>& List<T, ARRAYSIZE>::operator = (const List<T, ARRAYSIZE>& l) {
    copyAll(l);
    
    return *this;
}

#endif // LIST_H_INCLUDED