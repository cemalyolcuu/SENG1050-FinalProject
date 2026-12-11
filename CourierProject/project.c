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

int main(void)
{
    HashTable* hashTable = initializeHashTable();

    if (hashTable == NULL)
    {
        return 1;
    }

    free(hashTable);

    return 0;
}