#include "loader.h"
#include <stdio.h>
#include <stdlib.h>
#include "search.h"




#define MAX_DOCS 1000
static Result results[MAX_DOCS];

static Document docs[MAX_DOCS];

int main(void)
{
    int n;
    int i;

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

    for (i = 0; i < n; i++) {
        free(docs[i].text);
    }

    return 0;
}