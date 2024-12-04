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

static void make_node(Ref position, ulong size);
static void addNode(Nodes* node);
static void check_node(Nodes* node);
static Nodes* find_node(Ref ref);
static void compact();


// global varaibles
Nodes* head;
Nodes* tail;
uchar* buffer = NULL;
uchar* b1 = NULL;
uchar* b2 = NULL;
ulong freeptr;
ulong idCounter;

void initPool() {

    b1 = malloc(sizeof(uchar) * MEMORY_SIZE);
    b2 = malloc(sizeof(uchar) * MEMORY_SIZE);
    buffer = b1;
    freeptr = 0;
    idCounter = 1;
    head = NULL;
    tail = head;
}

Ref insertObject(ulong size) {

    assert(size >= 0);
    Ref address = NULL_REF;

    if ((freeptr < MEMORY_SIZE) && (MEMORY_SIZE - freeptr > size)) {
        // Now we need to add this to our list
        address = freeptr;
        make_node(address, size);
        freeptr += size; // given them the space

    } // else either if need to defragment, it still out of space we cannot do anything
    else {
        compact();
        if (freeptr < MEMORY_SIZE && MEMORY_SIZE - freeptr > size) {
            address = freeptr;
            make_node(address, size);
        }

    }

    return address;
}

static void make_node(Ref position, ulong size) {

    Nodes* newNode = malloc(sizeof(Nodes));
    newNode->id = idCounter++;
    newNode->refCount = 1;
    newNode->next = NULL;
    newNode->start = position;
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
    if (buffer == b1) {

        Nodes* currNode = head;
        while (currNode != NULL) {
            for (ulong i = currNode->start; i < currNode->size + currNode->start; i++) {
                b2[counter] = b1[i];
                counter++;
            }
            currNode = currNode->next;
        }
        buffer = b2;
    }
    else if (buffer == b2) {

        Nodes* currNode = head;
        while (currNode != NULL) {
            for (ulong i = currNode->start; i < currNode->size + currNode->start; i++) {
                b2[counter] = b1[i];
                counter++;
            }
            currNode = currNode->next;
        }
        buffer = b1;
    }

    freeptr = counter;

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
    }

    // check if we need to remove it
    if (desiredNode->refCount <= 0) {
        Nodes* curr = head;
        Nodes* prev = NULL;
        int removed = 0;

        while (curr != NULL && !removed) {

            if (curr->id == desiredNode->id) {
                prev->next = curr->next;

                if (curr->next == NULL) { // need to update the tail if removing the last element
                    tail = prev;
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

static Nodes* find_node(Ref ref) {

    assert(ref >= 0 && ref < MEMORY_SIZE);

    Nodes* curr = head;
    int found = 0; // false, later you can make it bool

    while (curr != NULL && !found) {

        if (curr->start == ref) {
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
        objRef = &buffer[ref];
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
    assert(node->size >= 0 && node->size < MEMORY_SIZE);
    assert(node->id > 0);
    assert(node->refCount > 0);

}

