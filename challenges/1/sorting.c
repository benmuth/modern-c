#include "sorting.h"
#include <stdio.h>
#include <stdlib.h>

double *merge(double list_a[], int list_a_len, double list_b[],
              int list_b_len) {
  int size = list_a_len + list_b_len;
  double *buffer = calloc(size, sizeof(double));

  for (int i = 0, j = 0; i + j < size;) {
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

int main(int argv, char **argc) {
  printf("Hello world!\n");

  double input[] = {6.7, 1.4, 5.8, 8.3, 4.4, 9.2, 3.6};
  int len = sizeof(input) / sizeof(double);
  print_list(input, len);
  printf("input addr: %p\n", (void *)input);

  merge_sort(input, len);
  print_list(input, len);
  printf("input addr: %p\n", (void *)input);
  return 0;
}
