//an example test.c to test inverted index can work correctly


#include <stdio.h>
#include "inverted_index.h"

int main(void)
{
    // Initialize
    index_init();

    // Document 1
    index_add_token("hello", 1);
    index_add_token("world", 1);
    index_add_token("hello", 1);
    index_add_token("hello", 1);

    // Document 2
    index_add_token("hello", 2);
    index_add_token("project", 2);

    // Document 3
    index_add_token("world", 3);
    index_add_token("project", 3);

    // Display results
    index_display();

    return 0;
}
