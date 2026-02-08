// implementing hashing: hashing takes in a values and runs it through an algorithm to give yoy another values

#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node
{
    string phrase;
    struct node *next;
} node;

node *table[26];

int hash(string phrase);
// bool unload(node, *list);

int main(void)
{
    // Add item on the list
    for (int i = 0; i < 3; i++)
    {
    string phrase = get_string("Enter a new phrase: ");

    // Find the phrase bucket

    int bucket = hash(phrase);
    printf("%s hashes to %i\n.", phrase, bucket);
    }

}

int hash(string phrase)
{
    // returns a number from 0 - 25 depending on the first character of the phrase

    return toupper(phrase[0]) - 'A';
}
