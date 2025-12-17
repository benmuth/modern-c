enum dir {
  ASC,
  DES,
};

// MERGE SORT
// double
void merge_sort_double(double *input, int len, enum dir d);

double *merge_double(double *list_a, int list_a_len, double *list_b,
                     int list_b_len, enum dir d);

void test_sorted_double(double *a, int len, enum dir d);

void test_merge_double(double *a, int a_len, double *b, int b_len, enum dir d);

// string
void merge_sort_str(char **input, int len, enum dir d);

char **merge_str(char **list_a, int list_a_len, char **list_b, int list_b_len,
                 enum dir d);

void test_sorted_str(char **a, int len, enum dir d);

void test_merge_str(char **a, int a_len, char **b, int b_len, enum dir d);
