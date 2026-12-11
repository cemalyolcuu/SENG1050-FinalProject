/*
 * FILE          : project.c
 * PROJECT       : SENG1050 - Group Final Project
 * PROGRAMMERS   : Cemal Yolcu, Ridwan Oseni Abiodun
 * FIRST VERSION : 2026-12-10
 * DESCRIPTION   :
 * This program manages courier parcels using a
 * hash table and binary search trees.
 * Parcels are organized by country and weight.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 127

typedef struct ParcelNode
{
    char* destination;
    int weight;
    float valuation;
    struct ParcelNode* leftChild;
    struct ParcelNode* rightChild;
} ParcelNode;

typedef struct HashTable
{
	ParcelNode* table[SIZE];
} HashTable;

/*
 * FUNCTION    : djb2
 * DESCRIPTION : Calculates a hash value using the country name.
 * PARAMETERS  : char* country : Name of the destination country
 * RETURNS     : unsigned long : Calculated hash value
 */
unsigned long djb2(char* country)
{
    unsigned long hash = 5381;
    int character;

    while ((character = *country++) != '\0')
    {
        hash = ((hash << 5) + hash) + character;
    }

    return hash;
}

/*
 * FUNCTION    : initializeHashTable
 * DESCRIPTION : Creates a hash table and sets all buckets to NULL.
 * PARAMETERS  : None
 * RETURNS     : HashTable* : Pointer to the new hash table,
 *               or NULL if memory allocation fails.
 */
HashTable* initializeHashTable(void)
{
    HashTable* hashTable = (HashTable*)malloc(sizeof(HashTable));

    if (hashTable == NULL)
    {
        printf("Error: Memory allocation failed.\n");
        return NULL;
    }

    for (int i = 0; i < SIZE; i++)
    {
        hashTable->table[i] = NULL;
    }

    return hashTable;
}

/*
 * FUNCTION    : createParcelNode
 * DESCRIPTION : Creates a new parcel node and allocates memory.
 * PARAMETERS  : char* destination : Country name
 *               int weight : Parcel weight in grams
 *               float valuation : Parcel value
 * RETURNS     : ParcelNode* : New node or NULL if allocation fails
 */
ParcelNode* createParcelNode(char* destination, int weight, float valuation)
{
    ParcelNode* newNode = (ParcelNode*)malloc(sizeof(ParcelNode));

    if (newNode == NULL)
    {
        return NULL;
    }
    newNode->destination = (char*)malloc(strlen(destination) + 1);

    if (newNode->destination == NULL)
    {
        free(newNode);
        return NULL;
    }

    strcpy_s(newNode->destination, strlen(destination) + 1, destination);
    newNode->weight = weight;
    newNode->valuation = valuation;
    newNode->leftChild = NULL;
    newNode->rightChild = NULL;
    return newNode;
}

/*
 * FUNCTION    : insertIntoBST
 * DESCRIPTION : Inserts a parcel into the BST based on weight.
 * PARAMETERS  : ParcelNode* root : Root of the BST
 *               char* destination : Country name
 *               int weight : Parcel weight in grams
 *               float valuation : Parcel value
 * RETURNS     : ParcelNode* : Root of the BST
 */
ParcelNode* insertIntoBST(ParcelNode* root, char* destination, int weight, float valuation)
{
    if (root == NULL)
    {
        return createParcelNode(destination, weight, valuation);
    }

    if (weight < root->weight)
    {
        root->leftChild = insertIntoBST(root->leftChild, destination, weight, valuation);
    }
    else if (weight > root->weight)
    {
        root->rightChild = insertIntoBST(root->rightChild, destination, weight, valuation);
    }
    return root;
}

/*
 * FUNCTION    : insertIntoHashTable
 * DESCRIPTION : Finds the bucket using djb2 and inserts
 *               the parcel into that bucket's BST.
 * PARAMETERS  : HashTable* hashTable : The hash table
 *               char* destination : Country name
 *               int weight : Parcel weight in grams
 *               float valuation : Parcel value
 * RETURNS     : void : Nothing
 */
void insertIntoHashTable(HashTable* hashTable, char* destination, int weight, float valuation)
{
    int index = (int)(djb2(destination) % SIZE);
    hashTable->table[index] = insertIntoBST(hashTable->table[index], destination, weight, valuation);
}

/*
 * FUNCTION    : freeBST
 * DESCRIPTION : Frees all nodes and destination strings
 *               in a binary search tree.
 * PARAMETERS  : ParcelNode* root : Root of the BST
 * RETURNS     : void : Nothing
 */
void freeBST(ParcelNode* root)
{
    if (root == NULL)
    {
        return;
    }

    freeBST(root->leftChild);
    freeBST(root->rightChild);

    free(root->destination);
    free(root);
}

int main(void)
{
    HashTable* hashTable = initializeHashTable();

    if (hashTable == NULL)
    {
        return 1;
    }

    for (int i = 0; i < SIZE; i++)
    {
        freeBST(hashTable->table[i]);
    }
    free(hashTable);

    return 0;
}