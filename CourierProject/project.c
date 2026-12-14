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
 *               int* insertSuccess : Insertion result
 * RETURNS     : ParcelNode* : Root of the BST
 */
ParcelNode* insertIntoBST(ParcelNode* root, char* destination, int weight, float valuation, int* insertSuccess)
{
    if (root == NULL)
    {
        ParcelNode* newNode = createParcelNode(destination, weight, valuation);

        if (newNode == NULL)
        {
            *insertSuccess = 0;
        }

        return newNode;
    }

    if (weight < root->weight)
    {
        root->leftChild = insertIntoBST(root->leftChild, destination, weight, valuation, insertSuccess);
    }
    else if (weight > root->weight)
    {
        root->rightChild = insertIntoBST(root->rightChild, destination, weight, valuation, insertSuccess);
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
 * RETURNS     : int : 1 if successful, 0 if allocation fails
 */
int insertIntoHashTable(HashTable* hashTable, char* destination, int weight, float valuation)
{
    int index = (int)(djb2(destination) % SIZE);
    int insertSuccess = 1;

    hashTable->table[index] = insertIntoBST(hashTable->table[index], destination, weight, valuation, &insertSuccess);

    return insertSuccess;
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

/*
 * FUNCTION    : loadParcelsFromFile
 * DESCRIPTION : Reads parcel information from couriers.txt
 *               and inserts the parcels into the hash table.
 * PARAMETERS  : HashTable* hashTable : The hash table
 * RETURNS     : int : 1 if successful, 0 if an error occurs
 */
int loadParcelsFromFile(HashTable* hashTable)
{
    FILE* file = NULL;
    char line[128];
    char destination[21];
    int weight = 0;
    float valuation = 0.0f;
    int lineNumber = 0;
    int recordCount = 0;

    if (fopen_s(&file, "couriers.txt", "r") != 0 || file == NULL)
    {
        printf("Error: Cannot open couriers.txt.\n");
        return 0;
    }

    while (fgets(line, sizeof(line), file) != NULL)
    {
        lineNumber++;

        if (sscanf_s(line, " %20[^,], %d, %f",
            destination, (unsigned int)sizeof(destination), &weight, &valuation) != 3)
        {
            printf("Error: Invalid record at line %d.\n", lineNumber);
            fclose(file);
            return 0;
        }

        int length = (int)strlen(destination);

        while (length > 0 && destination[length - 1] == ' ')
        {
            destination[length - 1] = '\0';
            length--;
        }

        if (length == 0 || weight < 100 || weight > 50000 || valuation < 10.0f || valuation > 2000.0f)
        {
            printf("Error: Invalid parcel data at line %d.\n", lineNumber);
            fclose(file);
            return 0;
        }

        if (insertIntoHashTable(hashTable, destination, weight, valuation) == 0)
        {
            printf("Error: Memory allocation failed at line %d.\n", lineNumber);
            fclose(file);
            return 0;
        }

        recordCount++;
    }

    if (ferror(file))
    {
        printf("Error: Failed to read couriers.txt.\n");
        fclose(file);
        return 0;
    }

    fclose(file);

    if (recordCount == 0)
    {
        printf("Error: couriers.txt is empty.\n");
        return 0;
    }

    return 1;
}

/*
 * FUNCTION    : displayAllParcels
 * DESCRIPTION : Displays all parcels in the BST in weight order.
 * PARAMETERS  : ParcelNode* root : Root of the BST
 * RETURNS     : void : Nothing
 */
void displayAllParcels(ParcelNode* root)
{
    if (root == NULL)
    {
        return;
    }

    displayAllParcels(root->leftChild);

    printf("Destination: %s, Weight: %d g, Valuation: $%.2f\n", root->destination, root->weight, root->valuation);

    displayAllParcels(root->rightChild);
}

/*
 * FUNCTION    : displayParcelsByWeight
 * DESCRIPTION : Displays parcels lighter or heavier than
 *               the entered weight using BST traversal.
 * PARAMETERS  : ParcelNode* root : Root of the BST
 *               int weight : Weight entered by the user
 *               int showLighter : 1 for lighter, 0 for heavier
 * RETURNS     : int : Number of parcels displayed
 */
int displayParcelsByWeight(ParcelNode* root, int weight, int showLighter)
{
    int count = 0;

    if (root == NULL)
    {
        return 0;
    }

    count += displayParcelsByWeight(root->leftChild, weight, showLighter);

    if ((showLighter == 1 && root->weight < weight) || (showLighter == 0 && root->weight > weight))
    {
        printf("Destination: %s, Weight: %d g, Valuation: $%.2f\n", root->destination, root->weight, root->valuation);

        count++;
    }
    count += displayParcelsByWeight(root->rightChild, weight, showLighter);

    return count;
}

/*
 * FUNCTION    : calculateParcelTotals
 * DESCRIPTION : Calculates total weight and valuation
 *               of all parcels in a BST.
 * PARAMETERS  : ParcelNode* root : Root of the BST
 *               int* totalWeight : Total parcel weight
 *               double* totalValuation : Total parcel value
 * RETURNS     : void : Nothing
 */
void calculateParcelTotals(ParcelNode* root, int* totalWeight, double* totalValuation)
{
    if (root == NULL)
    {
        return;
    }

    calculateParcelTotals(root->leftChild, totalWeight, totalValuation);
    *totalWeight += root->weight;
    *totalValuation += root->valuation;
    calculateParcelTotals(root->rightChild, totalWeight, totalValuation);
}


/*
 * FUNCTION    : findPriceExtremes
 * DESCRIPTION : Finds the cheapest and most expensive
 *               parcels by checking all BST nodes.
 * PARAMETERS  : ParcelNode* root : Root of the BST
 *               ParcelNode** cheapest : Cheapest parcel
 *               ParcelNode** mostExpensive : Most expensive parcel
 * RETURNS     : void : Nothing
 */
void findPriceExtremes(ParcelNode* root, ParcelNode** cheapest,
    ParcelNode** mostExpensive)
{
    if (root == NULL)
    {
        return;
    }

    if (*cheapest == NULL ||
        root->valuation < (*cheapest)->valuation)
    {
        *cheapest = root;
    }

    if (*mostExpensive == NULL ||
        root->valuation > (*mostExpensive)->valuation)
    {
        *mostExpensive = root;
    }

    findPriceExtremes(root->leftChild, cheapest, mostExpensive);
    findPriceExtremes(root->rightChild, cheapest, mostExpensive);
}

/*
 * FUNCTION    : findWeightExtremes
 * DESCRIPTION : Finds the lightest and heaviest parcels
 *               by following the left and right child nodes.
 * PARAMETERS  : ParcelNode* root : Root of the BST
 *               ParcelNode** lightest : Lightest parcel
 *               ParcelNode** heaviest : Heaviest parcel
 * RETURNS     : void : Nothing
 */
void findWeightExtremes(ParcelNode* root, ParcelNode** lightest, ParcelNode** heaviest)
{
    ParcelNode* current = root;

    if (root == NULL)
    {
        *lightest = NULL;
        *heaviest = NULL;
        return;
    }

    while (current->leftChild != NULL)
    {
        current = current->leftChild;
    }

    *lightest = current;
    current = root;

    while (current->rightChild != NULL)
    {
        current = current->rightChild;
    }

    *heaviest = current;
}

int main(void)
{
    HashTable* hashTable = initializeHashTable();

    if (hashTable == NULL)
    {
        return 1;
    }

    int fileLoaded = loadParcelsFromFile(hashTable);

    if (fileLoaded)
    {
        char choice[16];
        char country[64];
        int index;
        ParcelNode* root;

        while (1)
        {
            printf("\n1. Display all parcels for a country\n");
            printf("2. Display parcels by weight\n");
            printf("3. Display total weight and valuation\n");
            printf("4. Display cheapest and most expensive parcels\n");
            printf("5. Display lightest and heaviest parcels\n");
            printf("6. Exit\n");
            printf("Enter choice: ");

            if (fgets(choice, sizeof(choice), stdin) == NULL)
            {
                break;
            }

            choice[strcspn(choice, "\r\n")] = '\0';

            if (strcmp(choice, "1") == 0)
            {
                printf("Enter country name: ");

                if (fgets(country, sizeof(country), stdin) == NULL)
                {
                    break;
                }

                country[strcspn(country, "\r\n")] = '\0';

                index = (int)(djb2(country) % SIZE);
                root = hashTable->table[index];

                if (root == NULL ||
                    strcmp(root->destination, country) != 0)
                {
                    printf("No parcels found for %s.\n", country);
                }
                else
                {
                    displayAllParcels(root);
                }
            }
            else if (strcmp(choice, "2") == 0)
            {
                char weightInput[32];
                char extra;
                int enteredWeight;
                int lighterCount;
                int heavierCount;

                printf("Enter country name: ");

                if (fgets(country, sizeof(country), stdin) == NULL)
                {
                    break;
                }

                country[strcspn(country, "\r\n")] = '\0';

                index = (int)(djb2(country) % SIZE);
                root = hashTable->table[index];

                if (root == NULL ||
                    strcmp(root->destination, country) != 0)
                {
                    printf("No parcels found for %s.\n", country);
                }
                else
                {
                    printf("Enter weight in grams: ");

                    if (fgets(weightInput, sizeof(weightInput), stdin) == NULL)
                    {
                        break;
                    }

                    if (sscanf_s(weightInput, "%d %c", &enteredWeight, &extra, (unsigned int)sizeof(extra)) != 1)
                    {
                        printf("Invalid weight.\n");
                    }
                    else
                    {
                        printf("\nParcels lighter than %d g:\n", enteredWeight);

                        lighterCount = displayParcelsByWeight(root, enteredWeight, 1);

                        if (lighterCount == 0)
                        {
                            printf("No lighter parcels found.\n");
                        }

                        printf("\nParcels heavier than %d g:\n", enteredWeight);

                        heavierCount = displayParcelsByWeight(root, enteredWeight, 0);

                        if (heavierCount == 0)
                        {
                            printf("No heavier parcels found.\n");
                        }
                    }
                }
            }
            else if (strcmp(choice, "3") == 0)
            {
                int totalWeight = 0;
                double totalValuation = 0.0;

                printf("Enter country name: ");

                if (fgets(country, sizeof(country), stdin) == NULL)
                {
                    break;
                }

                country[strcspn(country, "\r\n")] = '\0';

                index = (int)(djb2(country) % SIZE);
                root = hashTable->table[index];

                if (root == NULL || strcmp(root->destination, country) != 0)
                {
                    printf("No parcels found for %s.\n", country);
                }
                else
                {
                    calculateParcelTotals(root, &totalWeight, &totalValuation);

                    printf("Total parcel weight for %s: %d g\n", country, totalWeight);

                    printf("Total valuation for %s: $%.2f\n", country, totalValuation);
                }
            }
            else if (strcmp(choice, "4") == 0)
            {
                ParcelNode* cheapest = NULL;
                ParcelNode* mostExpensive = NULL;

                printf("Enter country name: ");

                if (fgets(country, sizeof(country), stdin) == NULL)
                {
                    break;
                }

                country[strcspn(country, "\r\n")] = '\0';

                index = (int)(djb2(country) % SIZE);
                root = hashTable->table[index];

                if (root == NULL || strcmp(root->destination, country) != 0)
                {
                    printf("No parcels found for %s.\n", country);
                }
                else
                {
                    findPriceExtremes(root, &cheapest, &mostExpensive);

                    printf("\nCheapest parcel for %s:\n", country);
                    printf("Destination: %s, Weight: %d g, Valuation: $%.2f\n", cheapest->destination, cheapest->weight, cheapest->valuation);

                    printf("\nMost expensive parcel for %s:\n", country);
                    printf("Destination: %s, Weight: %d g, Valuation: $%.2f\n", mostExpensive->destination, mostExpensive->weight, mostExpensive->valuation);
                }
            }
            else if (strcmp(choice, "5") == 0)
            {
                ParcelNode* lightest = NULL;
                ParcelNode* heaviest = NULL;

                printf("Enter country name: ");

                if (fgets(country, sizeof(country), stdin) == NULL)
                {
                    break;
                }
                country[strcspn(country, "\r\n")] = '\0';

                index = (int)(djb2(country) % SIZE);
                root = hashTable->table[index];

                if (root == NULL || strcmp(root->destination, country) != 0)
                {
                    printf("No parcels found for %s.\n", country);
                }
                else
                {
                    findWeightExtremes(root, &lightest, &heaviest);

                    printf("\nLightest parcel for %s:\n", country);
                    printf("Destination: %s, Weight: %d g, Valuation: $%.2f\n", lightest->destination, lightest->weight, lightest->valuation);

                    printf("\nHeaviest parcel for %s:\n", country);
                    printf("Destination: %s, Weight: %d g, Valuation: $%.2f\n", heaviest->destination, heaviest->weight, heaviest->valuation);
                }
            }
            else if (strcmp(choice, "6") == 0)
            {
                break;
            }
            else
            {
                printf("Invalid choice.\n");
            }
        }
    }

    for (int i = 0; i < SIZE; i++)
    {
        freeBST(hashTable->table[i]);
    }
    free(hashTable);

    return fileLoaded ? 0 : 1;
}