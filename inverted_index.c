
#include <stdio.h>
#include <string.h>
#include "inverted_index.h"  //myself statement function

WORD invertedIndex[MAX_WORDS];  //store every words

int wordCount = 0;  //number of different word

//initialization
void index_init(void)
{
    wordCount = 0;  
}

//add the token information 
void index_add_token(const char word[], int docID)  //receive word
{
    int i;  //for 
    int found = 0;

    //find the word
    if (word == NULL || strlen(word) == 0)  //avoid empty word
    {
        return;
    }   
    for (i = 0; i < wordCount; i++)
    {
        if (strcmp(invertedIndex[i].word, word) == 0)  //compare same or not
        {
            found = 1;  //already found
            break;  
        }
    }

    //if not found, create a new word 
    if (found == 0)
    {
        if (wordCount >= MAX_WORDS)  //avoid array over
        {
            printf("Index is full\n");
            return;
        }

        strcpy(invertedIndex[wordCount].word, word);  //string copy

        invertedIndex[wordCount].docCount = 0;  //initialization number in docs of this new word

        i = wordCount;  //find the new word
        wordCount++;
    }

    //find the document id
    int j;

    for (j = 0; j < invertedIndex[i].docCount; j++)  //check all document that have this word
    {
        if (invertedIndex[i].docIDs[j] == docID)  //i is word order, j is document id order
        {
            invertedIndex[i].frequency[j]++;   //increase the frequency
            return;  
        }
    }

    //if not found in early documents, add a new document id
    if (invertedIndex[i].docCount < MAX_DOCS)  //check the enough space
    {
        int position = invertedIndex[i].docCount;  //keep the correct position in array

        invertedIndex[i].docIDs[position] = docID;  //statement position
        invertedIndex[i].frequency[position] = 1;  //statement frequency
        invertedIndex[i].docCount++;  
    }

    else
    {
        printf("Document list is full\n");  
    }
}

//show the result
void index_display(void)
{
    int i, j;  //i for word, j for doc

    printf("\nINVERTED INDEX\n");  //title

    for (i = 0; i < wordCount; i++)
    {
        printf("\nWord: %s\n", invertedIndex[i].word); 

        for (j = 0; j < invertedIndex[i].docCount; j++)
        {
            printf("Document ID: %d, TF: %d\n",  //TF is term frequency
                   invertedIndex[i].docIDs[j],
                   invertedIndex[i].frequency[j]);
        }
    }
}
const WORD *index_lookup(const char *word)
{
    int i;
    if (word == NULL) {
        return NULL;
    }
    for (i = 0; i < wordCount; i++) {
        if (strcmp(invertedIndex[i].word, word) == 0) {
            return &invertedIndex[i];
        }
    }
    return NULL;
}int index_get_word_count(void)
{
    return wordCount;
}
