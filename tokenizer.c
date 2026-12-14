
#include <stdio.h>
#include <ctype.h>
#include "tokenizer.h"  //myself statement function

//tokenization function
int tokenize_text(const char text[], char words[][MAX_WORD_LENGTH])
{
    int i = 0;  //i: witch character
    int j = 0;  //j: where to place
    int wordCount = 0;  //number of tokenizer word

    while (text[i] != '\0')
    {
        if (isalpha((unsigned char)text[i])) //if it is letter
        {
            if (j < MAX_WORD_LENGTH - 1)  //avoid character over
            {
                words[wordCount][j] = tolower((unsigned char)text[i]);  //change type to lowercase 
                j++;
            }
        }
        else  //if not a letter
        {
            //avoid read the empty character
            if (j > 0)  
            {
                words[wordCount][j] = '\0'; //end the word

                wordCount++;
                j = 0; //initialization

                if (wordCount >= MAX_WORDS)  //avoid array over
                {
                    return wordCount;
                }
            }
        }
        i++; //read next character
    }

    if (j > 0 && wordCount < MAX_WORDS) //read the last word
    {
        words[wordCount][j] = '\0';  //end the last word
        wordCount++;
    }

    return wordCount;
}
