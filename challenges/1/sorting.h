enum dir {
  ASC,
  DES,
};

// MERGE SORT
// double
void merge_sort_double(double *input, int len, enum dir d);

double *merge_double(double *list_a, int list_a_len, double *list_b, int list_b_len, enum dir d);

void test_sorted_double(double *a, int len, enum dir d);

void test_merge_double(double *a, int a_len, double *b, int b_len, enum dir d);

// double *fill_with_data(double input[]);
