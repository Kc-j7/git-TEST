#include "loader.h"
#include <stdio.h>
#include <stdlib.h>

#define MAX_DOCS 1000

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

    for (i = 0; i < n; i++) {
        free(docs[i].text);
    }

    return 0;
}