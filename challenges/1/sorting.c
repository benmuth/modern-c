#include "sorting.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

double *merge(double list_a[], int list_a_len, double list_b[],
              int list_b_len) {
  int size = list_a_len + list_b_len;
  double *buffer = calloc(size, sizeof(double));

  for (int i = 0, j = 0; i + j < size;) {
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

void merge_sort(double *input, int len) {
  printf("starting merge with input addr: %p\n", (void *)input);
  if (len <= 1) {
    return;
  }
  printf("%d\n", len);

  double *first_half = input;
  int first_half_len = len / 2;

  double *second_half = input + first_half_len;
  int second_half_len = len - first_half_len;

  printf("first_half: %d\n", first_half_len);
  printf("second_half: %d\n", second_half_len);

  merge_sort(first_half, first_half_len);
  merge_sort(second_half, second_half_len);

  input = merge(first_half, first_half_len, second_half, second_half_len);
  printf("ending merge with input addr: %p\n", (void *)input);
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
  double sorted_list_a[] = {1.4, 3.6, 6.7};
  double sorted_list_b[] = {4.4, 5.8, 8.3, 9.2};
  int a_len = sizeof(sorted_list_a) / sizeof(double);
  int b_len = sizeof(sorted_list_b) / sizeof(double);

  test_merge(sorted_list_a, a_len, sorted_list_b, b_len);

  // double sorted_list[] = {1.4, 3.6, 5.8, 6.7};

  // test_sorted(sorted_list, 4);
  // printf("Hello world!\n");

  // double input[] = {6.7, 1.4, 5.8, 8.3, 4.4, 9.2, 3.6};
  // int len = sizeof(input) / sizeof(double);
  // print_list(input, len);
  // printf("input addr: %p\n", (void *)input);

  // merge_sort(input, len);
  // print_list(input, len);
  // printf("input addr: %p\n", (void *)input);
  return 0;
}
