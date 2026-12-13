#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "ir.h"

//The last search is stored here so option 6 can save it.
char         g_last_query[MAX_LINE] = "";
char         g_last_terms[MAX_TERMS][MAX_WORD];
int          g_last_n_terms = 0;
SearchResult g_last_results[MAX_HITS];
int          g_last_hits = 0;

//fgets keeps the '\n' at the end of the line, so cut the string
//at the first '\r' or '\n' and put the end marker there.
void remove_newline(char *s)
{
    int i = 0;

    while (s[i] != '\0' && s[i] != '\n' && s[i] != '\r')
        i++;

    s[i] = '\0';
}

//Copy a string safely: at most max-1 characters, then add '\0'.
void copy_string(char *dst, const char *src, int max)
{
    strncpy(dst, src, max - 1);
    dst[max - 1] = '\0';
}

//Return 1 when a query was read, 0 when the user cancelled.
int read_query(char *buf, int size)
{
    while (1) {
        printf("\nQuery (press Enter alone or :q to cancel): ");

        if (fgets(buf, size, stdin) == NULL)
            return 0;

        remove_newline(buf);

        if (buf[0] == '\0')         //empty query: ask again 
            continue;

        if (strcmp(buf, ":q") == 0)
            return 0;

        return 1;
    }
}

//Turn "renewable -energy  energy" into two words:
//   terms[0] = "renewable", terms[1] = "energy"
//The '-' works as a separator and the duplicate is removed. 
int split_query(const char *query, char terms[][MAX_WORD], int max_terms)
{
    char raw[MAX_WORD];
    char word[MAX_WORD];
    int  n = 0;
    int  i = 0;

    while (query[i] != '\0' && n < max_terms) {

        //skip every character that is not a letter or a digit
        while (query[i] != '\0' && !isalnum((unsigned char)query[i]))
            i++;
        if (query[i] == '\0')
            break;

        {
            int k = 0;
            while (query[i] != '\0' && isalnum((unsigned char)query[i])
                   && k < MAX_WORD - 1) {
                raw[k] = query[i];
                k++;
                i++;
            }
            raw[k] = '\0';
        }

        // Use B's function so the query and the index follow the
        //same rules; otherwise "Energy" would never match "energy". 
        normalize_word(raw, word, MAX_WORD);
        if (word[0] == '\0')
            continue;

        //drop repeated words: "energy energy" counts once
        {
            int t;
            int dup = 0;
            for (t = 0; t < n; t++) {
                if (strcmp(terms[t], word) == 0) {
                    dup = 1;
                    break;
                }
            }
            if (dup)
                continue;
        }

        copy_string(terms[n], word, MAX_WORD);
        n++;
    }

    return n;
}

void do_search(void)
{
    char         query[MAX_LINE];
    char         terms[MAX_TERMS][MAX_WORD];
    const char  *ptrs[MAX_TERMS];
    SearchResult results[MAX_HITS];
    int          n_terms;
    int          hits;
    int          i;

    if (get_doc_count() == 0) {
        printf("No documents loaded.  Use option 1 first.\n");
        return;
    }

    if (!read_query(query, MAX_LINE))
        return;

    n_terms = split_query(query, terms, MAX_TERMS);

    if (n_terms == 0) {             // e.g. the user typed "!!!" 
        printf("Empty query after normalization (only punctuation?).\n");
        return;
    }

    printf("Normalized terms (%d):", n_terms);
    for (i = 0; i < n_terms; i++)
        printf(" [%s]", terms[i]);
    printf("\n");

    for (i = 0; i < n_terms; i++)
        ptrs[i] = terms[i];

    // C returns the documents already sorted by score 
    hits = search(ptrs, n_terms, results, MAX_HITS);

    if (hits <= 0) {
        printf("No matching documents.\n");
        return;
    }

    // keep a copy of this search for option 6 
    copy_string(g_last_query, query, MAX_LINE);
    for (i = 0; i < n_terms; i++)
        copy_string(g_last_terms[i], terms[i], MAX_WORD);
    g_last_n_terms = n_terms;
    for (i = 0; i < hits && i < MAX_HITS; i++)
        g_last_results[i] = results[i];
    g_last_hits = hits;

    printf("\n%-4s %-6s %-24s %-6s\n", "Rank", "DocID", "File", "Score");
    printf("----------------------------------------------------\n");
    for (i = 0; i < hits && i < 10; i++) {
        printf("%-4d %-6d %-24s %-6d\n",
               i + 1, results[i].doc_id, results[i].filename, results[i].score);
    }
    printf("----------------------------------------------------\n");

    //a long result list is cut to ten rows 
    if (hits > 10)
        printf("Showing 10 of %d results.\n", hits);
    else
        printf("%d result(s).\n", hits);
}

void do_view(void)
{
    char     line[64];
    int      id;
    Document *docs;
    int      n;

    n = get_doc_count();
    if (n == 0) {
        printf("No documents loaded.\n");
        return;
    }

    printf("Document ID (0 - %d): ", n - 1);
    if (fgets(line, sizeof line, stdin) == NULL)
        return;

    //the id must be a number and inside the range 
    if (sscanf(line, "%d", &id) != 1 || id < 0 || id >= n) {
        printf("Invalid document ID.\n");
        return;
    }

    docs = get_documents();
    printf("\nID          : %d\n", docs[id].id);
    printf("File        : %s\n", docs[id].filename);
    printf("Title       : %s\n", docs[id].title);
    printf("Total terms : %d\n", docs[id].total_terms);
    printf("Unique terms: %d\n", docs[id].unique_terms);
}
