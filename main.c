#include "loader.h"
#include <stdio.h>
#include <stdlib.h>
#include "search.h"
#include "inverted_index.h"
#include <time.h>








static Result results[MAX_DOCS];
static Document docs[MAX_DOCS];

static Result idx_results[MAX_DOCS];

int main(void)
{
    int n;
    int i;

    typedef struct {
    const char *category;
    const char *words[3];
    int count;
} 

TestQuery;
TestQuery tests[6] = {
    {"Single term",   {"football"},              1},
    {"Common term",   {"the"},                   1},
    {"Rare term",     {"marathon"},              1},
    {"Multi terms",   {"football", "goal"},      2},
    {"No match",      {"quantumbanana"},         1},
    {"Three terms",   {"world", "cup", "final"}, 3}
};

clock_t t0, t1;
double build_ms;
int q, r;

    n = load_collection("manifest.txt", docs, MAX_DOCS);
    if (n < 0) {
        printf("Failed to load list.\n");
        return 1;
    }

    printf("Loaded %d documents\n", n);
    const char *keys[] = {"football", "goal"};
        int hits = search_linear(docs, n, keys, 2, results, MAX_DOCS);
        printf("Matched: %d\n", hits);
            for (i = 0; i < hits && i < 5; i++) {
                printf("#%d id=%d score=%d path=%s\n",
                     i + 1, results[i].doc_id, results[i].score,
                     docs[results[i].doc_id].path);
}





t0 = clock();
build_index_from_docs(docs, n);
t1 = clock();
build_ms = (double)(t1 - t0) * 1000.0 / CLOCKS_PER_SEC;
printf("Build index: %.2f ms (unique words: %d)\n\n",
       build_ms, index_get_word_count());

/* 2. 循环测 6 类查询：线性扫描 vs 倒排索引 */
printf("%-14s | %-6s | %-11s | %-11s | %s\n",
       "Category", "Hits", "Linear(ms)", "Index(ms)", "Match?");
for (q = 0; q < 6; q++) {
    int h1 = 0, h2 = 0;
    int lin_runs = 20;
    int idx_runs = 500;
    double ms_lin, ms_idx;

    t0 = clock();
    for (r = 0; r < lin_runs; r++) {
       h1 = search_linear(docs, n, tests[q].words, tests[q].count, results, MAX_DOCS);
    }
    t1 = clock();
    ms_lin = ((double)(t1 - t0) * 1000.0 / CLOCKS_PER_SEC) / lin_runs;

    t0 = clock();
    for (r = 0; r < idx_runs; r++) {
    h2 = search_indexed(n, tests[q].words, tests[q].count, idx_results, MAX_DOCS);
    }
    t1 = clock();
    ms_idx = ((double)(t1 - t0) * 1000.0 / CLOCKS_PER_SEC) / idx_runs;

    printf("%-14s | %-6d | %-11.4f | %-11.4f | %s\n",
           tests[q].category, h1, ms_lin, ms_idx,
           (h1 == h2 && (h1 == 0 || (results[0].doc_id == idx_results[0].doc_id && results[0].score == idx_results[0].score))) ? "YES" : "NO");
}

    for (i = 0; i < n; i++) {
        free(docs[i].text);
    }

    return 0;
}
