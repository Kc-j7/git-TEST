#include <stdio.h>
#include "ir.h"

void do_save(void)
{
    FILE *fp;
    int   i;

    if (g_last_hits <= 0) {
        printf("Nothing to save yet.  Please search first (option 4).\n");
        return;
    }

    fp = fopen("report.txt", "w");      //"w" creates or overwrites
    if (fp == NULL) {                   //always check fopen result
        printf("Error: cannot create report.txt (check write permission).\n");
        return;
    }

    fprintf(fp, "COMP1028 Document Search Report\n");
    fprintf(fp, "Query      : %s\n", g_last_query);

    fprintf(fp, "Normalized :");
    for (i = 0; i < g_last_n_terms; i++)
        fprintf(fp, " %s", g_last_terms[i]);
    fprintf(fp, "\n");

    fprintf(fp, "Hits       : %d\n\n", g_last_hits);

    //results are written as CSV so they open in a spreadsheet 
    fprintf(fp, "Rank,DocID,File,Score\n");
    for (i = 0; i < g_last_hits; i++) {
        fprintf(fp, "%d,%d,%s,%d\n",
                i + 1,
                g_last_results[i].doc_id,
                g_last_results[i].filename,
                g_last_results[i].score);
    }

    //fclose reports write errors, for example a full disk
    if (fclose(fp) != 0) {
        printf("Error: could not finish writing report.txt.\n");
        return;
    }

    printf("Saved %d result(s) to report.txt\n", g_last_hits);
}
