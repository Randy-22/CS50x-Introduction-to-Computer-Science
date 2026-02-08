#include <ctype.h>
#include <cs50.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int count_letters(string text);
int count_words(string text);
int count_sentences(string text);

int main(void)
{
    // Prompt the user for some text
    string text = get_string("Text: ");

    // Count the number of letters, words, and sentences in the text
    int letters = count_letters(text);
    int words = count_words(text);
    int sentences = count_sentences(text);

    // Compute the Coleman-Liau index

    float L = ((float) letters / words) * 100;
    float S = ((float) sentences / words) * 100;

    float index = 0.0588 * L - 0.296 * S - 15.8;
    //round index to the nearest whole number
    int grade = round(index);

    //check the grade

    if (grade < 1)
    {
        printf("Before Grade 1\n");
    }
    else if (grade > 16)
    {
        printf("Grade 16+\n");
    }
    else
    {
        printf("Grade %i\n", grade);
    }

}

int count_letters(string text)
{
    // count the total number of words.
    int letters = 0;

    for (int i = 0; text[i] != '\0'; i++)
    {
        if (isalpha(text[i]))
        {
            letters++;
        }
    }

    // Return the number of letters in text
    return letters;
}

int count_words(string text)
{
    // reading the total number of spaces and add one
    int spaces = 0;

    for (int i = 0; text[i] != '\0'; i++)
    {
        if (text[i] == ' ')
        {
            spaces++;
        }
    }

    // Return the number of words in text
    return spaces + 1;
}

int count_sentences(string text)
{
    int sentences = 0;

    // check for (!, ., ?) to mark the end of the sentence
    for (int i = 0; text[i] != '\0'; i++)
    {
        if (text[i] == '.'|| text[i] == '!' || text[i] == '?')
        {
            sentences++;
        }
    }

    // Return the number of sentences in text
    return sentences;
}
