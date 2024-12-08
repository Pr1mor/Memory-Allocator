#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "ObjectManager.h"

typedef struct NODES Nodes;

struct NODES
{
    Ref id;
    ulong size;
    ulong startPos;
    ulong refCount;

    Nodes* prev;
    Nodes* next;
};

Nodes* head;
Nodes* tail;
uchar* buffer;
ulong freeptr;
ulong idCounter;

static void make_node(ulong size);
static void addNode(Nodes* node);
static void compact();
static Nodes* find_node(Ref id);
static void removeNode(Nodes* node);

void initPool() {
    buffer = (uchar*)malloc(sizeof(uchar) * MEMORY_SIZE);
    freeptr = 0;
    idCounter = 1;
    head = NULL;
    tail = NULL;

}

Ref insertObject(ulong size) {

    assert(size >= 0 && size <= MEMORY_SIZE);
    assert(buffer != NULL);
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

static void make_node(ulong size) {
    assert(size >= 0 && size <= MEMORY_SIZE);

    Nodes* newNode = (Nodes*)malloc(sizeof(Nodes));
    newNode->id = idCounter++;
    newNode->refCount = 1;
    newNode->next = NULL;
    newNode->prev = tail;
    newNode->startPos = freeptr;
    newNode->size = size;

    // check Node

    addNode(newNode);

}

static void addNode(Nodes* node) {
    // check node

    if (head == NULL) {
        head = node;
        tail = node;
    }
    else {
        tail->next = node;
        tail = node;
    }
}

static void compact() {

    ulong counter = 0;

    ulong numObject = 0;
    ulong bytesInUse = 0;
    ulong freed = 0;

    uchar* newBuffer = (uchar*)malloc(sizeof(uchar) * MEMORY_SIZE);
    Nodes* currNode = head;
    while (currNode != NULL) {

        numObject++;
        bytesInUse += currNode->size;
        for (ulong i = currNode->startPos; i < currNode->startPos + currNode->size;i++) {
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
    free(temp);
    //change the start address of the nodes

}

void addReference(Ref ref) {
    assert(ref >= 0 && ref < MEMORY_SIZE);
    Nodes* desiredNode = find_node(ref);
    if (desiredNode != NULL) {
        desiredNode->refCount++;
    }
}

static Nodes* find_node(Ref id) {

    // assert(id > 0 && id < idCounter);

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

void dropReference(Ref ref) {
    assert(ref >= 0 && ref <= MEMORY_SIZE);

    Nodes* desiredNode = find_node(ref);

    if (desiredNode != NULL) {
        desiredNode->refCount--;

        if (desiredNode->refCount <= 0) {
            removeNode(desiredNode);
        }
    }
}

static void removeNode(Nodes* node) {
    assert(node != NULL);

    if (node->prev == NULL) {
        head = node->next;
        if (head != NULL) {
            head->prev = NULL;
        }
        else {
            tail = NULL; // the list is now empty
        }
    }
    else if (node->next == NULL) {
        tail = node->prev;
        if (tail != NULL) {
            tail->next = NULL;
        }
        else {
            head = NULL;
        }
    }
    else {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    node->prev = NULL;
    node->next = NULL;
    free(node);
}

void* retrieveObject(Ref ref) {
    assert(buffer != NULL);
    assert(ref >= 0 && ref <= MEMORY_SIZE);

    void* objRef = NULL;
    Nodes* desiredNode = find_node(ref);
    if (desiredNode != NULL) {
        objRef = &buffer[desiredNode->startPos];
    }

    return objRef;
}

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

void destroyPool() {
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






