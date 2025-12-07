#include "IntList.h"

#include <iostream>
#include <exception>

using std::ostream;

// destructor
// copy and assignment constructor in .h file
IntList::~IntList() {
    IntNode* currNode = dummyHead.next;
    while(currNode != &dummyTail) {
        IntNode* killNode = currNode;
        currNode = currNode->next;
        delete killNode;
    }
}

// O(1) time complexity as these are just assignemnt statements and repointing pointers.
void IntList::push_front(int value) {
    IntNode *newNode = new IntNode(value);
    newNode->prev = &dummyHead;
    newNode->next = newNode->prev->next;
    newNode->next->prev = newNode;
    dummyHead.next = newNode;
}

void IntList::pop_front() {
    // check if list is empty or not. if it is, then we should not do any operations on the list
    // Throwing an error because the user is trying to operate on an empty list
    if(empty()) throw std::runtime_error("Popping an element in an empty list");
    IntNode *killNode;
    killNode = dummyHead.next;
    dummyHead.next = killNode->next;
    killNode->next->prev = &dummyHead;
    delete killNode;
}

// O(1) time complexity as they are all assignment statements.
void IntList::push_back(int value) {
    IntNode *newNode = new IntNode(value);
    newNode->next = &dummyTail;
    newNode->prev = newNode->next->prev;
    newNode->prev->next = newNode;
    dummyTail.prev = newNode;
}

// O(1) time complexity because we are have a tail and can delete it. No need to iterate through the loop to find the end
void IntList::pop_back() {
    // Throwing an error because the user is trying to operate on an empty list
    if (empty()) throw std::runtime_error("Popping an element in an empty list");
    IntNode *killNode;
    killNode = dummyTail.prev;
    dummyTail.prev = killNode->prev;
    killNode->prev->next = &dummyTail;
    delete killNode;
}

// Returns if the list is empty in one line
bool IntList::empty() const {
    return (dummyHead.next == &dummyTail && dummyTail.prev == &dummyHead);
}

// Function to help print out the list with <<
ostream & operator<<(ostream &out, const IntList& rhs) {
    struct IntNode *currNode = rhs.dummyHead.next;
    while(currNode != &rhs.dummyTail) {
        out << currNode->data;
        // we call the dummy tail's prev's data because the dummyTail itself has no data
        // this if statements properly outputs the spaces
        if(currNode->data != rhs.dummyTail.prev->data) {
            out << ' ';
        }
        currNode = currNode->next;
    }
    return out;
}

// Starts at the dummyTail's prev and iterates to the front
void IntList::printReverse() const {
    IntNode *currNode = dummyTail.prev;
    while(currNode != &dummyHead) {
        std::cout << currNode->data;
        // properly outputs the spaces
        if(currNode->data != dummyHead.data) {
            std::cout << ' ';
        }
        currNode = currNode->prev;
    }
}
