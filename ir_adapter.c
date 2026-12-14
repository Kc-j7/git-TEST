#include "ir.h"
#include "bridge.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ADAPTER_MAX_ITEMS 800

static Document g_ui_items[ADAPTER_MAX_ITEMS];
static int g_ui_count = 0;
static int g_ui_indexed = 0;
static int g_atexit_set = 0;

static void fill_item_meta(int idx)
{
    const char *text = bridge_get_text(idx);
    const char *path = bridge_get_path(idx);
    int i = 0;
    int tlen = 0;
    int words = 0;
    int in_word = 0;

    g_ui_items[idx].id = idx;
    strncpy(g_ui_items[idx].filename, path, sizeof(g_ui_items[idx].filename) - 1);
    g_ui_items[idx].filename[sizeof(g_ui_items[idx].filename) - 1] = '\0';

    while (text[i] != '\0' && text[i] != '\n' && text[i] != '\r' &&
           tlen < (int)sizeof(g_ui_items[idx].title) - 1) {
        g_ui_items[idx].title[tlen++] = text[i++];
    }
    g_ui_items[idx].title[tlen] = '\0';

    for (i = 0; text[i] != '\0'; i++) {
        if (isalnum((unsigned char)text[i])) {
            if (!in_word) {
                words++;
                in_word = 1;
            }
        } else {
            in_word = 0;
        }
    }
    g_ui_items[idx].total_terms = words;
    g_ui_items[idx].unique_terms = 0;
}

int load_collection(const char *folder)
{
    int i;
    (void)folder; /* menu.c passes "./docs"; our manifest lists BBCSport paths */
    if (!g_atexit_set) {
        atexit(bridge_free_all);
        g_atexit_set = 1;
    }
    g_ui_count = bridge_load("manifest.txt");
    g_ui_indexed = 0;
    if (g_ui_count < 0) {
        g_ui_count = 0;
        return -1;
    }
    for (i = 0; i < g_ui_count && i < ADAPTER_MAX_ITEMS; i++) {
        fill_item_meta(i);
    }
    return g_ui_count;
}

int get_doc_count(void) { return g_ui_count; }
Document *get_documents(void) { return g_ui_items; }

void normalize_word(const char *in, char *out, int out_size)
{
    int i = 0, j = 0;
    if (out == NULL || out_size <= 0) return;
    if (in == NULL) { out[0] = '\0'; return; }
    while (in[i] != '\0' && j < out_size - 1) {
        if (isalnum((unsigned char)in[i])) {
            out[j++] = (char)tolower((unsigned char)in[i]);
        }
        i++;
    }
    out[j] = '\0';
}

int build_index(void)
{
    if (bridge_build_index() != 0) return -1;
    g_ui_indexed = 1;
    return 0;
}

int search(const char *terms[], int n_terms, SearchResult *out, int max_out)
{
    int ids[MAX_HITS];
    int scores[MAX_HITS];
    int limit = (max_out < MAX_HITS) ? max_out : MAX_HITS;
    int hits, i;

    if (!g_ui_indexed) {
        printf("Index not built yet. Use option 2 first.\n");
        return 0;
    }
    hits = bridge_search(terms, n_terms, ids, scores, limit);
    for (i = 0; i < hits; i++) {
        out[i].doc_id = ids[i];
        strncpy(out[i].filename, g_ui_items[ids[i]].filename,
                sizeof(out[i].filename) - 1);
        out[i].filename[sizeof(out[i].filename) - 1] = '\0';
        out[i].score = scores[i];
        out[i].matched_terms = 0;
    }
    return hits;
}

void show_index_stats(void)
{
    long total = 0;
    int i;
    for (i = 0; i < g_ui_count; i++) total += g_ui_items[i].total_terms;
    printf("Documents loaded : %d\n", g_ui_count);
    printf("Total terms      : %ld\n", total);
    printf("Index status     : %s\n", g_ui_indexed ? "Built" : "Not built");
    if (g_ui_indexed) {
        printf("Unique terms     : %d\n", bridge_unique_terms());
    }
}