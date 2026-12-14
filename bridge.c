#include "bridge.h"
#include "loader.h"
#include "search.h"
#include "inverted_index.h"
#include <stdlib.h>






static Document g_items[MAX_DOCS];
static int g_count = 0;
static Result g_tmp[MAX_DOCS];

int bridge_load(const char *list_path)
{
    bridge_free_all();
    g_count = load_documents(list_path, g_items, MAX_DOCS);
    return (g_count < 0) ? -1 : g_count;
}

int bridge_count(void) { return g_count; }

const char *bridge_get_path(int id)
{
    if (id < 0 || id >= g_count) return "";
    return g_items[id].path;
}

const char *bridge_get_text(int id)
{
    if (id < 0 || id >= g_count) return "";
    return (g_items[id].text != NULL) ? g_items[id].text : "";
}

int bridge_build_index(void)
{
    if (g_count <= 0) return -1;
   build_index_from_docs(g_items, g_count);
    return 0;
}

int bridge_search(const char *terms[], int n_terms,
                  int out_ids[], int out_scores[], int max_out)
{
    int limit = (max_out < MAX_DOCS) ? max_out : MAX_DOCS;
    int hits;
    if (limit <= 0) return 0;
    hits = search_indexed(g_count, terms, n_terms, g_tmp, MAX_DOCS);
    int i;
    for (i = 0; i < hits && i < limit; i++) {
        out_ids[i] = g_tmp[i].doc_id;
        out_scores[i] = g_tmp[i].score;
    }
    return (hits < limit) ? hits : limit;
}

int bridge_unique_terms(void) { return index_get_word_count(); }

void bridge_free_all(void)
{
    int i;
    for (i = 0; i < g_count; i++) {
        free(g_items[i].text);
        g_items[i].text = NULL;
    }
    g_count = 0;
}