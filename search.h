#ifndef SEARCH_H
#define SEARCH_H

#include "loader.h"

typedef struct {
    int doc_id;
    int score;
}  Result;


int score_document_linear(const Document *doc, const char *terms[], int num_terms);
void sort_results(Result results[], int count);
int search_linear(const Document docs[], int num_docs, const char *terms[], int num_terms, Result results[], int max_results);
void build_index_from_docs(const Document docs[], int num_docs);
int search_indexed(int num_docs, const char *terms[], int num_terms, Result results[], int max_results);

#endif

