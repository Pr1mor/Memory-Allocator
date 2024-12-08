/**
* ObjectManager.c
*
* COMP 2160 SECTION A01
* INSTRUCTOR Saulo Quinteiro dos Santos
* ASSIGNMENT Assignment #4, question #1
* AUTHOR Pratham Patel, 7992029
* 8 Decemeber 2024
*
* PURPOSE: To build an Object Manager, to help manage memory for the user
*/

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "ObjectManager.h"

typedef struct NODES Nodes;

// Nodes is a doubly linked list
struct NODES
{
    Ref id;
    ulong size;
    ulong startPos;
    ulong refCount;

    Nodes* prev;
    Nodes* next;
};

// Global Variables
Nodes* head;
Nodes* tail;
uchar* buffer;
ulong freeptr;
ulong idCounter;

// Private helper functions
static void make_node(ulong size);
static void addNode(Nodes* node);
static void compact();
static Nodes* find_node(Ref id);
static void removeNode(Nodes* node);
static void check_node(Nodes* node);

/*
    This functions initializes the object manager, by assigning a buffer of MEMORY_SIZE, and a head and tail for the linked list
*/
void initPool() {
    buffer = (uchar*)malloc(sizeof(uchar) * MEMORY_SIZE);
    freeptr = 0;
    idCounter = 1;
    head = NULL;
    tail = NULL;

#ifndef NDEBUG
    assert(buffer != NULL);
#endif
}

/*
    [This method inserts an object into the object manager]
    [It takes a ulong as a parameter]
    [It returns the Ref (ID) of the object for which the space as been allocated, if unable it returns 0 (NULL_REF)]
    [It starts by examining the size requested, if it can fit it straight it creates a node and adds it into the linked list and allocats the space required, if it cannot fit the object it calls compact which defragments the buffer and then tries to insert again if still not able to then returns NULL_REF]
*/

Ref insertObject(ulong size) {
#ifndef NDEBUG
    assert(size >= 0 && size <= MEMORY_SIZE);
    assert(buffer != NULL);
#endif
    Ref refId = NULL_REF;

    if (buffer != NULL && size >= 0 && size <= MEMORY_SIZE) {


        if (freeptr < MEMORY_SIZE && MEMORY_SIZE - freeptr >= size) {
            refId = idCounter;
            make_node(size);
            freeptr += size;
        }
        else {
            compact();
            if (freeptr < MEMORY_SIZE && MEMORY_SIZE - freeptr >= size) {
                refId = idCounter;
                make_node(size);
                freeptr += size;
            }
            else {
                printf("Unable to successfully complete memory allocation request.\n");
            }
        }
    }

    return refId;

}

/*
    [This function creates a node(struct) and adds it into the linked list]
    [It takes a ulong as a paramter]
    [It does not retunr anything it simply creates and adds the node]
    [It starts by allocating the memory in the heap and initializing the node, then it adds the node at the end of the list using another function]

*/
static void make_node(ulong size) {
#ifndef NDEBUG
    assert(size >= 0 && size <= MEMORY_SIZE);
#endif
    if (size >= 0 && size <= MEMORY_SIZE) {

        // creates node
        Nodes* newNode = (Nodes*)malloc(sizeof(Nodes));
        newNode->id = idCounter++;
        newNode->refCount = 1;
        newNode->next = NULL;
        newNode->prev = tail;
        newNode->startPos = freeptr;
        newNode->size = size;

        // adds it at the end
        addNode(newNode);
    }

}

/*
    [This function adds a node at the end of the list]
    [It takes a Nodes as a parameter]
    [It does not return anything it simply adds the node]
    [If the list is empty it makes the node head, otherwise it adds it after the tail, the reason I am keeping track of the tail is because it makes my adding O(1) rather than O(n)]
*/
static void addNode(Nodes* node) {

    check_node(node);

    if (head == NULL) {
        head = node;
        tail = node;
    }
    else {
        tail->next = node;
        tail = node;
    }
    check_node(node);
}

/*
    [This functions helps in the Mark and Sweep Defragmentation method]
    [It does not take any parameters]
    [It does not return anything, it simply just defraagments the buffer]
    [It starts by creating a newBuffer of the same size and then copying only the objects which are being used (the ones in the list), it also changes the starting address, and keep track of other garbage statistics. I create a new buffer rather than maintain 2 buffers as I find this more intuitive and it is not longer in anymeans]

*/
static void compact() {

    ulong counter = 0;

    ulong numObject = 0;
    ulong bytesInUse = 0;
    ulong freed = 0;
    ulong currStart = 0;

    uchar* newBuffer = (uchar*)malloc(sizeof(uchar) * MEMORY_SIZE);
    Nodes* currNode = head;
    while (currNode != NULL) {

        numObject++;
        bytesInUse += currNode->size;

        currStart = currNode->startPos;
        currNode->startPos = counter;
        for (ulong i = currStart; i < currStart + currNode->size;i++) {
            newBuffer[counter] = buffer[i];
            counter++;
        }
        currNode = currNode->next;
    }
    freed = freeptr - bytesInUse;
    freeptr = counter;
    fprintf(stdout, "\nGarbage Collector Statistics:\n");
    fprintf(stdout, "objects: %lu, bytes in use: %lu, freed: %lu\n\n", numObject, bytesInUse, freed);

    uchar* temp = buffer;
    buffer = newBuffer;
    free(temp); // freeing the old buffer


}

/*
    [This function increases the refCount of the given ID in the list]
    [It takes a Ref(ID) as parameter]
    [It does not return anything, it simply increments the refCount]
    [It first finds the desired node, if the ID is not present its NULL, then it just increments the refCount by 1]
*/
void addReference(Ref ref) {
#ifndef NDEBUG
    assert(ref >= 0 && ref < MEMORY_SIZE);
#endif
    if (ref >= 0 && ref < MEMORY_SIZE) {

        Nodes* desiredNode = find_node(ref);
        if (desiredNode != NULL) {
            desiredNode->refCount++;
        }
    }
}

/*
    [This function finds a node from the list of a given ID]
    [It takes a Ref as parameter ]
    [It returns a Nodes* pointing to the desired node]
    [It iterates through the entire list to find the node with given ID, if the node is not present or the list is empty then it returns NULL]
*/
static Nodes* find_node(Ref id) {

#ifndef NDEBUG
    assert(id >= 0 && id < MEMORY_SIZE);
#endif

    Nodes* currNode = head;
    int found = 0;
    while (currNode != NULL && !found) {

        if (currNode->id == id) {
            found = 1;
        }
        else {
            currNode = currNode->next;
        }
    }

    return currNode; // can return null, if id not found, or list is empty
}

/*
    [This function decrements the reference of a given ID]
    [It takes a Ref (ID) as parameter]
    [It does not return anything it simply decrements the refCount]
    [It starts by finding the node with the given ID, if found it just decrements the refCount of the node by 1, if the count becomes 0 it removes the node from the list using another function]

*/

void dropReference(Ref ref) {
#ifndef NDEBUG
    assert(ref >= 0 && ref <= MEMORY_SIZE);
#endif

    if (ref >= 0 && ref <= MEMORY_SIZE) {
        Nodes* desiredNode = find_node(ref);

        if (desiredNode != NULL) {
            desiredNode->refCount--;

            if (desiredNode->refCount <= 0) {
                removeNode(desiredNode);
            }
        }
    }
}

/*
    [This function removes a node from the list]
    [It takes a Nodes* as a parameter]
    [It does not return anything it simply removes the node]
    [It checks the position of the node (is it the first, middle or the last node) and depending on that it removes and maintains the linked list structure, in the end it frees the node from the heap]
*/

static void removeNode(Nodes* node) {

    // check_node(node);

    if (node != NULL) {
        if (node->prev == NULL) { // if the node is first
            head = node->next;
            if (head != NULL) {
                head->prev = NULL;
            }
            else {
                tail = NULL; // the list is now empty
            }
        }
        else if (node->next == NULL) { // if the node is last
            tail = node->prev;
            if (tail != NULL) {
                tail->next = NULL;
            }
            else {
                head = NULL;
            }
        }
        else { // if node is somewhere in the middle
            node->prev->next = node->next;
            node->next->prev = node->prev;
        }

        node->prev = NULL;
        node->next = NULL;
        free(node);
    }

}

/*
    [This functions gives a pointer from the buffer pointing to a given ID]
    [It takes a Ref (ID) as parameter]
    [It returns a void* pointing to the memory in the buffer]
    [It starts by finding the node of the given ID, then it returns the address of the starting position of that node in the buffer]
*/

void* retrieveObject(Ref ref) {
#ifndef NDEBUG
    assert(buffer != NULL);
    assert(ref >= 0 && ref <= MEMORY_SIZE);
#endif

    void* objRef = NULL;
    if (buffer != NULL && ref >= 0 && ref <= MEMORY_SIZE) {

        Nodes* desiredNode = find_node(ref);
        if (desiredNode != NULL) {
            objRef = &buffer[desiredNode->startPos];
        }
    }
    return objRef;
}

/*
    [This function prints the contents of the list]
    [It does not take any parameter]
    [It does not return anything, it simply prints to the console]
    [It iterates throught the linked list (object in use) and prints important information about each object]
*/

void dumpPool() {
    Nodes* currNode = head;
    fprintf(stdout, "\n");
    while (currNode != NULL) {
        fprintf(stdout, "--------------------------------\n");
        fprintf(stdout, "ID: %lu\n", currNode->id);
        fprintf(stdout, "Reference Count: %lu\n", currNode->refCount);
        fprintf(stdout, "Start Address: %lu\n", currNode->startPos);
        fprintf(stdout, "Size: %lu\n", currNode->size);

        currNode = currNode->next;
    }
    fprintf(stdout, "--------------------------------\n");

}

/*
    [This function destroys the object manager]
    [It does not take any parameter]
    [It does not return anything it simply destroyes the object manager]
    [It iterate through the linked list freeing each node, it also frees the buffer and resets all the global variables]
*/

void destroyPool() {

#ifndef NDEBUG
    assert(buffer != NULL);
#endif

    if (buffer != NULL) {

        Nodes* currNode = head;
        while (currNode != NULL) {
            free(currNode->prev);
            currNode = currNode->next;
        }
        free(buffer);

        freeptr = 0;
        idCounter = 0;
        tail = NULL;
        head = NULL;
        buffer = NULL;
    }
}

// Invariants

/*
    This is invariant function meant to check the state of a node (struct)
*/
static void check_node(Nodes* node) {

#ifndef NDEBUG
    assert(node != NULL);
    assert(node->startPos >= 0 && node->startPos < MEMORY_SIZE);
    assert(node->size >= 0 && node->size <= MEMORY_SIZE);
    assert(node->id > 0);
    assert(node->refCount > 0);
#endif
}
