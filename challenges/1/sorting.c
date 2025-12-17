#include "sorting.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

enum dir d = DES;

// DOUBLES

// merges two sorted arrays of doubles
double *merge_double(double list_a[], int list_a_len, double list_b[],
                     int list_b_len, enum dir d) {
  int size = list_a_len + list_b_len;
  double *buffer = calloc(size, sizeof(double));

  for (int i = 0, j = 0; i + j < size;) {
    // when we reach the end of one array, we just add from the other array
    if (j >= list_b_len) {
      buffer[i + j] = list_a[i];
      i++;
      continue;
    }

    if (i >= list_a_len) {
      buffer[i + j] = list_b[j];
      j++;
      continue;
    }

    // copy the next value into the buffer
    double next;
    if (d == ASC) {
      next = list_a[i] < list_b[j] ? list_a[i++] : list_b[j++];
    } else {
      next = list_a[i] > list_b[j] ? list_a[i++] : list_b[j++];
    }

    // we increment i or j in the previous conditional, so we remove that effect
    // here
    buffer[i + j - 1] = next;
  }

  return buffer;
}

// sorts an array of doubles
void merge_sort_double(double *input, int len, enum dir d) {
  if (len <= 1) {
    return;
  }

  double *first_half = input;
  int first_half_len = len / 2;

  double *second_half = input + first_half_len;
  int second_half_len = len - first_half_len;

  merge_sort_double(first_half, first_half_len, d);
  merge_sort_double(second_half, second_half_len, d);

  double *res =
      merge_double(first_half, first_half_len, second_half, second_half_len, d);

  // copy the resulting array into the original array
  for (int i = 0; i < first_half_len + second_half_len; i++) {
    input[i] = res[i];
  }

  free(res);
}

void print_list_double(double *input, int len) {
  for (int i = 0; i < len; i++) {
    printf("%f ", input[i]);
  }
  printf("\n");
}

void test_sorted_double(double *a, int len, enum dir d) {
  double prev = d == ASC ? -INFINITY : INFINITY;
  for (int i = 0; i < len; i++) {
    if (d == ASC) {
      assert(a[i] >= prev);
    } else {
      assert(a[i] <= prev);
    }
    prev = a[i];
  }
}

void test_merge_double(double *a, int a_len, double *b, int b_len, enum dir d) {
  test_sorted_double(a, a_len, d);
  test_sorted_double(b, b_len, d);
  int total_len = a_len + b_len;
  double *res = merge_double(a, a_len, b, b_len, d);

  printf("merged list: ");
  for (int i = 0; i < total_len; i++) {
    printf("%f ", res[i]);
  }
  printf("\n");

  test_sorted_double(res, total_len, d);
  free(res);
}

// STRINGS

// returns a value greater than zero if a lexicographically follows b, and less
// than zero if a lexicographically precedes b
int str_cmp(char *a, char *b) {
  for (; *a == *b && *a; a++, b++)
    ;
  return *a - *b;
}

char **merge_str(char **a, int a_len, char **b, int b_len, enum dir d) {
  int size = a_len + b_len;
  char **buffer = calloc(size, sizeof(char *));

  for (int i = 0, j = 0; i + j < size;) {
    // when we reach the end of one array, we just add from the other array
    if (j >= b_len) {
      buffer[i + j] = a[i];
      i++;
      continue;
    }

    if (i >= a_len) {
      buffer[i + j] = b[j];
      j++;
      continue;
    }

    // copy the next value into the buffer
    char *next;
    if (d == ASC) {
      next = str_cmp(a[i], b[j]) < 0 ? a[i++] : b[j++];
    } else {
      next = str_cmp(a[i], b[j]) > 0 ? a[i++] : b[j++];
    }

    // we increment i or j in the previous conditional, so we remove that effect
    // here
    buffer[i + j - 1] = next;
  }

  return buffer;
}

// sorts an array of strings
void merge_sort_str(char **input, int len, enum dir d) {
  if (len <= 1) {
    return;
  }

  char **first_half = input;
  int first_half_len = len / 2;

  char **second_half = input + first_half_len;
  int second_half_len = len - first_half_len;

  merge_sort_str(first_half, first_half_len, d);
  merge_sort_str(second_half, second_half_len, d);

  char **res =
      merge_str(first_half, first_half_len, second_half, second_half_len, d);

  // copy the resulting array into the original array
  for (int i = 0; i < first_half_len + second_half_len; i++) {
    input[i] = res[i];
  }

  free(res);
}

void print_list_str(char **input, int len) {
  for (int i = 0; i < len; i++) {
    printf("%s ", input[i]);
  }
  printf("\n");
}

void test_sorted_str(char **a, int len, enum dir d) {
  char *prev = d == ASC ? "\0" : "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~";
  for (int i = 0; i < len; i++) {
    if (d == ASC) {
      assert(str_cmp(a[i], prev) >= 0);
    } else {
      assert(str_cmp(a[i], prev) <= 0);
    }
    prev = a[i];
  }
}

void test_merge_str(char **a, int a_len, char **b, int b_len, enum dir d) {
  test_sorted_str(a, a_len, d);
  test_sorted_str(b, b_len, d);
  int total_len = a_len + b_len;
  char **res = merge_str(a, a_len, b, b_len, d);

  printf("merged list: ");
  for (int i = 0; i < total_len; i++) {
    printf("%s ", res[i]);
  }
  printf("\n");

  test_sorted_str(res, total_len, d);
  free(res);
}

int main(int argc, char **argv) {
  // DOUBLES
  double input_double[] = {6.7, 1.4, 5.8, 8.3, 4.4, 9.2, 3.6};
  int input_double_len = sizeof(input_double) / sizeof(double);

  print_list_double(input_double, input_double_len);

  merge_sort_double(input_double, input_double_len, d);

  print_list_double(input_double, input_double_len);
  test_sorted_double(input_double, input_double_len, d);

  // this is just to make sure test_merge_double isn't dead code
  double *a = input_double;
  int len_a = input_double_len / 2;
  double *b = input_double;
  int len_b = input_double_len - len_a;

  test_merge_double(a, len_a, b, len_b, d);

  // STRINGS
  char *input_str[] = {"crab", "mango", "apple", "bed", "manhole", "bee"};
  int input_str_len = sizeof(input_str) / sizeof(char *);

  print_list_str(input_str, input_str_len);

  merge_sort_str(input_str, input_str_len, d);

  print_list_str(input_str, input_str_len);
  test_sorted_str(input_str, input_str_len, d);

  return 0;
}
