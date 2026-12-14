
#include <stdio.h>
#include <ctype.h>
#include "tokenizer.h"

// Tokenization function
int tokenize_text(const char text[], char words[][MAX_WORD_LENGTH])
{
    int i = 0;
    int j = 0;
    int wordCount = 0;

    while (text[i] != '\0')
    {
        if (isalpha((unsigned char)text[i])) // identify letters
        {
            if (j < MAX_WORD_LENGTH - 1)
            {
                words[wordCount][j] = tolower((unsigned char)text[i]);
                j++;
            }
        }
        else
        {
            if (j > 0)
            {
                words[wordCount][j] = '\0'; // end word

                wordCount++;
                j = 0; // reset

                if (wordCount >= MAX_WORDS)
                {
                    return wordCount;
                }
            }
        }

        i++; // read next character
    }

    if (j > 0 && wordCount < MAX_WORDS) // for last word
    {
        words[wordCount][j] = '\0';
        wordCount++;
    }

    return wordCount;
}
