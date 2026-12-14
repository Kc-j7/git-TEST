#ifndef BRIDGE_H
#define BRIDGE_H

int bridge_load(const char *list_path);
int bridge_count(void);
const char *bridge_get_path(int id);
const char *bridge_get_text(int id);
int bridge_build_index(void);
int bridge_search(const char *terms[], int n_terms,
                  int out_ids[], int out_scores[], int max_out);
int bridge_unique_terms(void);
void bridge_free_all(void);

#endif