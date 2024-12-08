#include <stdio.h>
#include <stdlib.h>
#include "ObjectManager.h"

int testPassed = 0;
int testFailed = 0;

// Harness Functions
void testingInsertObject();
void testingRetrieveObject();
void testingAddReference();
void testingDropReference();

// Actual Test Functions
void testInitPool();
void testDestroyPool();
void testInsertObject(ulong size, Ref expectedId);
void testRetrieveObject(Ref givenId, int expected);
void testAddReference(Ref ref);
void testDropReference(Ref ref);

int main() {

    testInitPool();
    testDestroyPool();
    testingInsertObject();
    testingRetrieveObject();
    testingAddReference();
    testingDropReference();
    printf("-----------------------------------------------------\n");


    printf("\nThe number of tests executed: %d\n", testFailed + testPassed);
    printf("Test Passed: %d\n", testPassed);
    printf("Test Failed: %d\n", testFailed);
    return EXIT_SUCCESS;
}


void testingInsertObject() {

    printf("-----------------------------------------------------\n");
    initPool();
    printf("\n##### Testing insertObject() General Cases #####\n\n");
    testInsertObject(MEMORY_SIZE / 2, 1);
    testInsertObject(10200, 2);

    printf("\n##### Testing insertObject() Edge Cases #####\n\n");
    dropReference(2);
    testInsertObject(MEMORY_SIZE / 2, 3); // will call compact
    testInsertObject(10000, 0); // will call compact but still cannot add

    destroyPool();

}

void testingRetrieveObject() {

    printf("-----------------------------------------------------\n");
    initPool();

    insertObject(10); // ID 1
    insertObject(100); // ID 2
    insertObject(100); // ID 3
    insertObject(100); // ID 4
    printf("\n##### Testing retrieveObject() General Cases #####\n\n");
    testRetrieveObject(1, 1); // expected true
    testRetrieveObject(2, 1); // expected true


    printf("\n##### Testing retrieveObject() Edge Cases #####\n\n");
    dropReference(2);
    dropReference(3);
    testRetrieveObject(2, 0); // removed it from the list, now expecting false
    testRetrieveObject(3, 0); // expected false

    destroyPool();

}

void testingAddReference() {

    printf("-----------------------------------------------------\n");
    initPool();
    insertObject(100); // ID 1
    insertObject(100); // ID 2
    insertObject(100); // ID 3
    printf("\n#####  Testing addReference() General Cases #####\n\n");
    dumpPool();
    printf("Expecting the refCount of ID 1 to increase by 1\n");
    testAddReference(1);


    printf("\n#####  Testing addReference() Edge Cases #####\n\n");
    dropReference(2);
    printf("Expecting nothing, as ID 2 has been removed from the list\n");
    dumpPool();
    testAddReference(2);
    printf("Expecting nothing, as ID 4 has never been in the list\n");
    dumpPool();
    testAddReference(4);


    destroyPool();
}

void testingDropReference() {

    printf("-----------------------------------------------------\n");
    initPool();
    insertObject(100); // ID 1
    insertObject(100); // ID 2
    insertObject(100); // ID 3
    insertObject(100); // ID 4
    printf("\n##### Testing dropReference() General Cases #####\n\n");
    dumpPool();
    printf("\nExpecting the refCount of ID 1 to decrese by 1 (thereby removing it from the list)\n");
    testDropReference(1); // drop first
    printf("\nExpecting the refCount of ID 2 to decrese by 1 (thereby removing it from the list)\n");
    testDropReference(2); // drop middle
    printf("\nExpecting the refCount of ID 4 to decrese by 1 (thereby removing it from the list)\n");
    testDropReference(4); // drop last

    printf("\n##### Testing dropReference() Edge Cases #####\n\n");
    dumpPool();
    printf("\nExpecting nothing, as ID 1 has been removed from the list\n");
    testDropReference(1); // drop which is already dropped
    printf("\nExpecting nothing, as ID 5 has never been in the list\n");
    testDropReference(5); // drop which was never inserted


    destroyPool();
}


void testInitPool() {

    printf("-----------------------------------------------------\n");
    printf("\n##### Testing init() function #####\n\n");
    printf("Initailizing a memory pool\n");
    initPool();
    dumpPool(); // printing the pool to ensure proper initialization
    testPassed++;
}

void testDestroyPool() {

    printf("-----------------------------------------------------\n");
    printf("\n##### Testing destroyPool() General Case #####\n\n");
    initPool();
    insertObject(100);
    insertObject(100);
    dumpPool(); // printing the pool
    printf("Destroying a non-empty pool, an printing the contents after destroying\n");
    destroyPool();
    dumpPool(); // printing the pool after destroying, should not print anything
    testPassed++;

    printf("\n##### Testing destroyPool() Edge Case \n\n");
    initPool();
    dumpPool();
    printf("Destroying a empty pool, an printing the contents after destroying\n");
    destroyPool();
    dumpPool();
    testPassed++;
}

void testInsertObject(ulong size, Ref expectedId) {

    printf("Inserting an object of size %lu into the buffer\n", size);
    Ref ref = insertObject(size);
    if (ref == expectedId) {
        if (expectedId == NULL_REF) {
            printf("PASSED! Correctly did not provide the space, as buffer cannot accomodate an object of size %lu\n\n", size);
        }
        else {
            printf("PASSED! Correctly provided an object with a size of %lu in the buffer\n\n", size);
        }

        testPassed++;
    }
    else {

        if (expectedId == NULL_REF) {
            printf("FAILED! Added an object of size %lu into the buffer, when it should not have\n\n", size);
        }
        else {
            printf("FAILED! Unable to add an object of size %lu into the buffer\n\n", size);
        }

        testFailed++;
    }
}

void testRetrieveObject(Ref givenId, int expeceted) {

    printf("Retrieving an object of the ID: %lu\n", givenId);
    void* addressptr = retrieveObject(givenId);
    if (expeceted) {

        if (addressptr != NULL) {
            printf("PASSED! Found the address to the given Ref ID: %lu\n\n", givenId);
            testPassed++;
        }
        else {
            printf("FAILED! Expected an address to the given Ref ID: %lu, but recieved NULL\n\n", givenId);
            testFailed++;
        }
    }
    else {
        if (addressptr != NULL) {
            printf("FAILED! Expected NULL, but got an address int the buffer\n\n");
            testFailed++;
        }
        else {
            printf("PASSED! Expected NULL, got NULL\n\n");
            testPassed++;
        }
    }
}

void testAddReference(Ref ref) {

    printf("Incrementing the Ref with ID %lu\n", ref);
    addReference(ref);

    printf("List of objects in use after incrementing the reference\n");
    dumpPool();
    testPassed++;
}

void testDropReference(Ref ref) {
    printf("Decrementing the Ref with ID %lu\n", ref);
    dropReference(ref);

    printf("List of objects in use after decrementing the reference\n");
    dumpPool();
    testPassed++;
}