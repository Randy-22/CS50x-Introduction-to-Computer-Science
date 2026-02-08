#include <cs50.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct node
{
    string phrase;
    struct node *next;
} node;

#define LIST_SIZE 2

bool unload(node *list);
// void visualizer(node *list);

int main(void)
{
    node *list = NULL;

    // TODO: add a phrase to the list

    // add an item to the list
    for (int i = 0; i < LIST_SIZE; i++)
    {
        string phrase = get_string("Enter a new phrase: ");

        // TODO; add in a new to the new node  in list
        node *n = malloc(sizeof(node));

        if (n == NULL)
        {
            return 1;
        }
        // grab it to the node struct
        n->phrase = phrase;
        n->next = list;

        list = n;

        // visualize the list after adding in one node
        // visualizer(list);
    }

    // free memory
    if (!unload(list ))
    {
        printf("Error freeing the list.\n");
        return 1;
    }
}

bool unload(node *list)
{
    //free up the list
    node *ptr  = list;

    while (ptr != NULL)
    {
        ptr = list->next;
        free(list);
        list = ptr;
    }
    return true;
}

// void visualizer(node *list){
//     printf("+------Visualizer---------\n");

//     printf("Location %p\n", next);
//     printf("Phrase: %s\n", phrase);
//     // printf("node: %s\n", );
// }
