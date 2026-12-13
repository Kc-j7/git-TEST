#include <stdio.h>
#include <string.h>
#include "ir.h"

char g_line[64];                    // one line typed by the user 

void show_menu(void)
{
    printf("\n========= Document Search System =========\n");
    printf("  1. Load Collection\n");
    printf("  2. Build Index\n");
    printf("  3. Show Statistics\n");
    printf("  4. Search\n");
    printf("  5. View Document\n");
    printf("  6. Save Results / Report\n");
    printf("  7. Exit\n");
    printf("==========================================\n");
    printf("Choice: ");
}

//Read one whole line, then convert it to an integer.
// scanf("%d") is not used here: it leaves the '\n' in the input
// buffer, so the next fgets() would read an empty line.          
int read_choice(void)
{
    int value;

    if (fgets(g_line, sizeof g_line, stdin) == NULL)
        return -1;                  // end of input 

    if (sscanf(g_line, "%d", &value) != 1)
        return -1;                 

    return value;
}

void do_load(void)
{
    int n = load_collection("./docs");

    if (n < 0)
        printf("Error: cannot read the folder ./docs\n");
    else
        printf("Loaded %d documents.\n", n);
}

void do_build(void)
{
    if (get_doc_count() == 0) {     // nothing to index yet 
        printf("No documents loaded.  Use option 1 first.\n");
        return;
    }
    if (build_index() == 0)
        printf("Index built.\n");
    else
        printf("Error: index could not be built.\n");
}

void do_stats(void)
{
    show_index_stats();
}

int main(void)
{
    int choice = 0;

    while (choice != 7) {
        show_menu();

        choice = read_choice();

        if (choice < 0) {           // bad input must not crash the program 
            printf("\nInvalid input.  Please type a number 1-7.\n");
            continue;
        }

        switch (choice) {
        case 1: do_load();   break;
        case 2: do_build();  break;
        case 3: do_stats();  break;
        case 4: do_search(); break;
        case 5: do_view();   break;
        case 6: do_save();   break;
        case 7: printf("Goodbye.\n"); break;
        default:
            printf("Invalid choice: %d (choose 1-7)\n", choice);
        }
    }
    return 0;
}
