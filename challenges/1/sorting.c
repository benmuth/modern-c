#include "sorting.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

// merges two sorted arrays
double *merge(double list_a[], int list_a_len, double list_b[],
              int list_b_len) {
  int size = list_a_len + list_b_len;
  // TODO: don't leak this
  double *buffer = calloc(size, sizeof(double));

  for (int i = 0, j = 0; i + j < size;) {
    // handle reaching the end of an array by ignoring it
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

    // copy the next smallest value into the buffer
    if (list_a[i] < list_b[j]) {
      buffer[i + j] = list_a[i];
      i++;
    } else {
      buffer[i + j] = list_b[j];
      j++;
    }
  }

  return buffer;
}

// sorts an array
void merge_sort(double *input, int len) {
  if (len <= 1) {
    return;
  }

  double *first_half = input;
  int first_half_len = len / 2;

  double *second_half = input + first_half_len;
  int second_half_len = len - first_half_len;

  merge_sort(first_half, first_half_len);
  merge_sort(second_half, second_half_len);

  double *res = merge(first_half, first_half_len, second_half, second_half_len);

  // copy the resulting array into the original array
  for (int i = 0; i < first_half_len + second_half_len; i++) {
    input[i] = res[i];
  }
}

void print_list(double *input, int len) {
  for (int i = 0; i < len; i++) {
    printf("%f ", input[i]);
  }
  printf("\n");
}

void test_sorted(double *a, int len) {
  double prev = -INFINITY;
  for (int i = 0; i < len; i++) {
    assert(a[i] >= prev);
    prev = a[i];
  }
}

void test_merge(double *a, int a_len, double *b, int b_len) {
  test_sorted(a, a_len);
  test_sorted(b, b_len);
  int total_len = a_len + b_len;
  double *res = merge(a, a_len, b, b_len);

  printf("merged list: ");
  for (int i = 0; i < total_len; i++) {
    printf("%f ", res[i]);
  }
  printf("\n");

  test_sorted(res, total_len);
}

int main(int argv, char **argc) {
  double input[] = {6.7, 1.4, 5.8, 8.3, 4.4, 9.2, 3.6};
  int len = sizeof(input) / sizeof(double);
  print_list(input, len);

  merge_sort(input, len);

  test_sorted(input, len);
  print_list(input, len);
  return 0;
}
