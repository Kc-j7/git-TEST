#include "search.h"
#include <ctype.h>
#include <string.h>
#include "inverted_index.h"

#define MAX_TOKEN_LEN 64

int score_document_linear(const Document *doc, const char *keys[], int num_keys)
{
    const char *text;
    char token[MAX_TOKEN_LEN];
    int points = 0;
    size_t i = 0;

    if (doc == NULL || doc->text == NULL || keys == NULL || num_keys <= 0) {
        return 0;
    }

    text = doc->text;
    while (text[i] != '\0') {
        int len = 0;
        int k;

// skip delimiters
        while (text[i] != '\0' && !isalnum((unsigned char)text[i])) {
            i++;
        }
        if (text[i] == '\0') {
            break;
        }

// lowercase token
        while (text[i] != '\0' && isalnum((unsigned char)text[i])) {
            if (len < MAX_TOKEN_LEN - 1) {
                token[len] = (char)tolower((unsigned char)text[i]);
                len++;
            }
            i++;
        }
        token[len] = '\0';

// match query terms
        for (k = 0; k < num_keys; k++) {
            if (strcmp(token, keys[k]) == 0) {
                points++;
                break;
            }
        }
    }

    return points;
}

/* higher score, lower id */
static int is_before(Result a, Result b)
{
    if (a.score != b.score) {
        return a.score > b.score;
    }
    return a.doc_id < b.doc_id;
}

/* insertion sort */
void sort_results(Result items[], int count)
{
    int i;

    for (i = 1; i < count; i++) {
        Result key = items[i];
        int j = i - 1;

        while (j >= 0 && is_before(key, items[j])) {
            items[j + 1] = items[j];
            j--;
        }
        items[j + 1] = key;
    }
}

int search_linear(const Document list[], int num_items,
                const char *keys[], int num_keys,
                Result out[], int max_out)
{
    int hit_count = 0;
    int i;

    if (list == NULL || num_items <= 0 || keys == NULL || num_keys <= 0 ||
        out == NULL || max_out <= 0) {
        return 0;
    }

    for (i = 0; i < num_items; i++) {
        int pts = score_document_linear(&list[i], keys, num_keys);
        if (pts > 0 && hit_count < max_out) {
            out[hit_count].doc_id = list[i].id;
            out[hit_count].score = pts;
            hit_count++;
        }
    }

    sort_results(out, hit_count);
    return hit_count;
}

void build_index_from_docs(const Document docs[], int num_docs)
{
    int i;
    index_init();

    for (i = 0; i < num_docs; i++) {
        const char *text = docs[i].text;
        char token[MAX_TOKEN_LEN];
        size_t pos = 0;

        if (text == NULL) {
            continue;
        }
        while (text[pos] != '\0') {
            int len = 0;
            while (text[pos] != '\0' && !isalnum((unsigned char)text[pos])) {
                pos++;
            }
            if (text[pos] == '\0') {
                break;
            }
            while (text[pos] != '\0' && isalnum((unsigned char)text[pos])) {
                if (len < MAX_TOKEN_LEN - 1) {
                    token[len] = (char)tolower((unsigned char)text[pos]);
                    len++;
                }
                pos++;
            }
            token[len] = '\0';
            index_add_token(token, docs[i].id);
        }
    }
}

/* indexed search */
int search_indexed(int num_items, const char *keys[], int num_keys,
                   Result out[], int max_out)
{
    int scores[MAX_DOCS] = {0};   /* doc score map */
    int hit_count = 0;
    int k, d;

    if (num_items <= 0 || num_items > MAX_DOCS || keys == NULL ||
        num_keys <= 0 || out == NULL || max_out <= 0) {
        return 0;
    }

    for (k = 0; k < num_keys; k++) {
        const WORD *entry = index_lookup(keys[k]);
        int j;

        if (entry == NULL) {
            continue;   /* not found */
        }
        for (j = 0; j < entry->docCount; j++) {
            int id = entry->docIDs[j];
            if (id >= 0 && id < num_items) {
                scores[id] += entry->frequency[j];
            }
        }
    }

    for (d = 0; d < num_items; d++) {
        if (scores[d] > 0 && hit_count < max_out) {
            out[hit_count].doc_id = d;
            out[hit_count].score = scores[d];
            hit_count++;
        }
    }

   sort_results(out, hit_count);
    return hit_count;
}

