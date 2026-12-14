// project.h -- shared header for the document search program.
// Every .c file starts with:  #include "ir.h"  

#ifndef IR_H
#define IR_H

#define MAX_WORD   64      // longest word we keep              
#define MAX_TERMS  16      // max words in one query            
#define MAX_HITS   50      // max results we store              
#define MAX_LINE   256     // max length of one input line      

// one document (built by member B) 
typedef struct {
    int  id;
    char filename[128];
    char title[128];
    int  total_terms;
    int  unique_terms;
} Document;

// one search result (built by member C) 
typedef struct {
    int  doc_id;
    char filename[128];
    int  score;
    int  matched_terms;
} SearchResult;

//  member B 
int       load_collection(const char *folder);
int       get_doc_count(void);
Document *get_documents(void);
void      normalize_word(const char *in, char *out, int out_size);

// member C 
int  build_index(void);
int  search(const char *terms[], int n_terms, SearchResult *out, int max_out);
void show_index_stats(void);

// member A 
int  read_query(char *buf, int size);
int  split_query(const char *query, char terms[][MAX_WORD], int max_terms);
void do_search(void);
void do_view(void);
void do_save(void);

//the last search, kept for report.c 
extern char         g_last_query[MAX_LINE];
extern char         g_last_terms[MAX_TERMS][MAX_WORD];
extern int          g_last_n_terms;
extern SearchResult g_last_results[MAX_HITS];
extern int          g_last_hits;

#endif
