#include "ObjectManager.h"
#include <stdlib.h>
#include <assert.h>
#include <stdio.h>

typedef struct NODES Nodes;

struct NODES {

    Ref start;
    ulong size;
    int id;
    int refCount;

    Nodes* next;

};

static void make_node(Ref position, ulong size);
static void addNode(Nodes* node);
static void check_node(Nodes* node);
static Nodes* find_node(Ref ref);


// global varaibles
Nodes* head;
Nodes* tail;
uchar* buffer;
ulong curr;
int idCounter;

void initPool() {

    buffer = malloc(sizeof(uchar) * MEMORY_SIZE);
    curr = 0;
    idCounter = 1;
    head = NULL;
    tail = head;
}

Ref insertObject(ulong size) {

    assert(size >= 0);
    Ref address = NULL_REF;

    if ((curr < MEMORY_SIZE) && (MEMORY_SIZE - curr > size)) {
        // Now we need to add this to our list
        address = curr;
        make_node(address, size);
        curr += size; // given them the space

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


void dumpPool() {
    Nodes* curr = head;

    printf("\n");
    while (curr != NULL) {

        printf("--------------------------------\n");
        printf("ID: %d\n", curr->id);
        printf("Reference Count: %d\n", curr->refCount);
        printf("Start Address: %lu\n", curr->start);
        printf("Size: %lu\n", curr->size);

        curr = curr->next;
    }
    printf("--------------------------------\n");

}


// Invaraints
static void check_node(Nodes* node) {

    assert(node != NULL);
    assert(node->start >= 0 && node->start < MEMORY_SIZE);
    assert(node->size >= 0 && node->size < MEMORY_SIZE);
    assert(node->id > 0);
    assert(node->refCount > 0);

}

