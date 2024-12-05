#include "ObjectManager.h"
#include <stdlib.h>
#include <assert.h>
#include <stdio.h>

typedef struct NODES Nodes;

struct NODES {

    Ref start;
    ulong size;
    ulong id;
    ulong refCount;

    Nodes* next;

};

static void make_node(ulong size);
static void addNode(Nodes* node);
static void check_node(Nodes* node);
static Nodes* find_node(Ref ref);
static void compact();
static void cleanBuffer(uchar* memBlock);


// global varaibles
Nodes* head;
Nodes* tail;
uchar* buffer = NULL;
uchar* b1 = NULL;
uchar* b2 = NULL;
ulong freeptr;
ulong idCounter;

void initPool() {

    b1 = (uchar*)malloc(sizeof(uchar) * MEMORY_SIZE);
    b2 = (uchar*)malloc(sizeof(uchar) * MEMORY_SIZE);
    buffer = b1;
    freeptr = 0;
    idCounter = 1;
    head = NULL;
    tail = head;
}

Ref insertObject(ulong size) {

    assert(size >= 0);
    Ref refId = NULL_REF;

    if ((freeptr < MEMORY_SIZE) && (MEMORY_SIZE - freeptr >= size)) {
        // Now we need to add this to our list
        make_node(size);
        freeptr += size; // given them the space
        refId = idCounter - 1;

    } // else either if need to defragment, it still out of space we cannot do anything
    else {
        compact();

        if (freeptr < MEMORY_SIZE && MEMORY_SIZE - freeptr >= size) {
            make_node(size);
            freeptr += size;
            refId = idCounter - 1;
        }
        else {

            printf("Unable to successfully complete memory allocation request.\n");
        }

    }

    return refId;
}

static void make_node(ulong size) {

    Nodes* newNode = (Nodes*)malloc(sizeof(Nodes));
    newNode->id = idCounter++;
    newNode->refCount = 1;
    newNode->next = NULL;
    newNode->start = freeptr;
    newNode->size = size;

    addNode(newNode);

}

static void addNode(Nodes* node) {

    check_node(node);

    // empty list
    if (head == NULL) {
        head = node;
        tail = head;
    }
    else {
        tail->next = node;
        tail = node;
    }
}

static void compact() {
    ulong counter = 0;
    ulong numObjects = 0;
    ulong bytesInuse = 0;
    ulong freed = 0;
    if (buffer == b1) {

        Nodes* currNode = head;
        while (currNode != NULL) {

            numObjects++;
            bytesInuse += currNode->size;
            for (ulong i = currNode->start; i < currNode->size + currNode->start; i++) {
                b2[counter] = b1[i];
                counter++;
            }
            currNode = currNode->next;
        }
        buffer = b2;
        freed = freeptr - bytesInuse;
        cleanBuffer(b1);

    }
    else if (buffer == b2) {

        Nodes* currNode = head;
        while (currNode != NULL) {
            numObjects++;
            bytesInuse += currNode->size;
            for (ulong i = currNode->start; i < currNode->size + currNode->start; i++) {
                b2[counter] = b1[i];
                counter++;
            }
            freed = freeptr - bytesInuse;
            currNode = currNode->next;
        }
        buffer = b1;
        cleanBuffer(b2);
    }

    freeptr = counter;
    printf("Garbage Collector Statistics:\n");
    printf("objects: %lu, bytes in use: %lu, freed: %lu\n", numObjects, bytesInuse, freed);

}

static void cleanBuffer(uchar* memBlock) {

    for (ulong i = 0; i < MEMORY_SIZE; i++) {
        memBlock[i] = '\0';
    }
}

void addReference(Ref ref) {
    assert(ref >= 0 && ref < MEMORY_SIZE);

    Nodes* desiredNode = find_node(ref);
    if (desiredNode != NULL) {
        desiredNode->refCount++;
    }
}

void dropReference(Ref ref) {
    assert(ref >= 0 && ref < MEMORY_SIZE);

    Nodes* desiredNode = find_node(ref);
    if (desiredNode != NULL) {
        desiredNode->refCount--;

        if (desiredNode->refCount <= 0) {
            Nodes* curr = head;
            Nodes* prev = NULL;
            int removed = 0;

            while (curr != NULL && !removed) {

                if (curr->id == desiredNode->id) {


                    if (prev == NULL) { // removing the first element
                        head = curr->next;
                        removed = 1;
                    }

                    if (curr->next == NULL) { // need to update the tail if removing the last element
                        tail = prev;
                    }

                    if (!removed) {
                        prev->next = curr->next;
                    }
                    free(curr); // need a seperate method?
                    removed = 1;
                }
                else {
                    prev = curr;
                    curr = curr->next;
                }
            }
        }
    }

    // check if we need to remove it

}

static Nodes* find_node(Ref ref) {

    assert(ref >= 0 && ref < MEMORY_SIZE);

    Nodes* curr = head;
    int found = 0; // false, later you can make it bool

    while (curr != NULL && !found) {

        if (curr->id == ref) {
            found = 1;
        }
        else {
            curr = curr->next;
        }
    }

    return curr; // this can return null if ref not present, or the list is empty

}

void* retrieveObject(Ref ref) {

    assert(ref >= 0 && ref < MEMORY_SIZE);
    assert(buffer != NULL);

    Nodes* desiredNode = find_node(ref);
    void* objRef = NULL;
    if (desiredNode != NULL) {
        objRef = &buffer[desiredNode->start];
    }
    return objRef;
}


void dumpPool() {
    Nodes* curr = head;

    printf("\n");
    while (curr != NULL) {

        printf("--------------------------------\n");
        printf("ID: %lu\n", curr->id);
        printf("Reference Count: %lu\n", curr->refCount);
        printf("Start Address: %lu\n", curr->start);
        printf("Size: %lu\n", curr->size);

        curr = curr->next;
    }
    printf("--------------------------------\n");

}

void destroyPool() {

    // freeing the linked list
    Nodes* currNode = head;
    while (currNode != NULL) {

        Nodes* prev = currNode;
        currNode = currNode->next;
        free(prev);
    }

    // freeing the buffer
    free(b1);
    free(b2);
    buffer = NULL;
}
// Invaraints
static void check_node(Nodes* node) {

    assert(node != NULL);
    assert(node->start >= 0 && node->start < MEMORY_SIZE);
    assert(node->size >= 0 && node->size <= MEMORY_SIZE);
    assert(node->id > 0);
    assert(node->refCount > 0);

}

