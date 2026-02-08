#include <ctype.h>
#include <cs50.h>
#include <stdio.h>
#include <string.h>

int compute_score(string word);

//declare global variables
int values[] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};

int main(void)
{
    // prompt the user for input (player 1 and player 2)
    string player1 = get_string("Player 1: ");
    string player2 = get_string("Player 2: ");

    //compute the score of each word

    int score1 = compute_score(player1);
    int score2 = compute_score(player2);


    //print the winner
    if (score1 > score2)
    {
        printf("Player 1 wins!\n");
    }

    else if (score1 < score2)
    {
        printf("Player 2 wins!\n");
    }

    else
    {
        printf("Tie");
    }
}

int compute_score(string word)
{
    int score = 0;

    for (int i = 0, len = strlen(word); i < len; i++)
    {
        if (isupper(word[i]))
        {
            score += values[word[i] - 'A'];
        }
        else if (islower(word[i]))
        {
            score += values[word[i] - 'a'];
        }
    }

    return score;
}
