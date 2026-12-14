//an example test.c to test Tokenization can work correctly

#include <stdio.h>
#include "tokenizer.h"

int main(void)
{
    char text[] = "Hello world! I am doing the project.";

    char words[MAX_WORDS][MAX_WORD_LENGTH];

    int count;

    count = tokenize_text(text, words);

    printf("Total words: %d\n", count);

    for (int i = 0; i < count; i++)
    {
        printf("%s\n", words[i]);
    }

    return 0;
}
