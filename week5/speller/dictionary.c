// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// TODO: Choose number of buckets in hash table
const unsigned int N = 1000;

// word count
unsigned int word_count = 0;

// Hash table
node *table[N];

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // TODO
    // search the table at the specific location of the index
    for (node *cursor = table[hash(word)]; cursor != NULL; cursor = cursor->next)
    {
        if (strcasecmp(cursor->word, word) == 0)
        {
            return true;
        }
    }

    // return false if the word is not there
    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    // TODO: Improve this hash function
    // Normalize: take first two characters (case-insensitive)
    char c1 = tolower(word[0]);
    char c2 = (word[1] != '\0') ? tolower(word[1]) : 'a';

    // Convert letters to numbers
    int val1 = c1 - 'a';
    int val2 = c2 - 'a';

    // Combine into a single bucket index
    unsigned int hash_value = (val1 * 26 + val2) % N;

    return hash_value;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // TODO
    // Open the dictionary file
    FILE *source = fopen(dictionary, "r");
    if (source == NULL)
    {
        return false;
    }

    char word[LENGTH + 1];

    // Read each word in the file
    while (fscanf(source, "%s", word) != EOF)
    {
        // create a new node for each word
        node *n = malloc(sizeof(node));
        if (n == NULL)
        {
            return false;
        }

        // copy the word into the node
        strcpy(n->word, word);

        // update count of words
        word_count++;

        // Add each word to the hash table
        int bucket = hash(n->word);

        // insert node into hash table at that location (linked list insert at head)
        n->next = table[bucket];
        table[bucket] = n;
    }
    // Close the dictionary file
    fclose(source);

    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    // TODO
    return word_count;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    node *tmp, *cursor;

    // Cycles through each hashtable index
    for (int i = 0; i < N; i++)
    {
        // Go to the prox i if there is nothing in the table [i]
        if (table[i] == NULL)
        {
            continue;
        }

        cursor = table[i];
        tmp = cursor;

        // Free the hastable
        while (cursor->next != NULL)
        {
            // point to the next node first so as not to lose the adress
            cursor = cursor->next;
            free(tmp);
            // point to the node actual node to free
            tmp = cursor;
        }
        free(cursor);
    }

    return true;
}
