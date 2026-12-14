//Interface

//Header Grand
#ifndef INVERTED_INDEX_H  
#define INVERTED_INDEX_H  

#define MAX_WORDS 20000 
#define MAX_DOCS 800  
#define WORD_LENGTH 64 


typedef struct  //rename
{
    char word[WORD_LENGTH];
    int docIDs[MAX_DOCS];  //record place of word
    int frequency[MAX_DOCS];  //record times in one doc
    int docCount;  //record number of doc
} WORD;  //new name

//function declaration
void index_init(void);  //initialization
void index_add_token(const char word[], int docID);  //update
void index_display(void);  //show the result

const WORD *index_lookup(const char *word);
int index_get_word_count(void);

#endif  //end of Header Grand
