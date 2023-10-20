#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int array_size = 40;

double *calc_graph() {
    double *a = malloc(array_size * sizeof(double));

    int offset = array_size / 2;
    int scaling_factor = array_size / 10;
    for (int i = 0; i < array_size; i++) {
        double d_i = (double)(i - offset);
        double x = cos(d_i / scaling_factor);
        a[i] = x;
    }

    return a;
}

void print_graph(double a[]) {
    for (int i = 0; i < array_size; i++) {
        int y_val = abs((int)floor(a[i] * 30));
        for (int j = 0; j < y_val; j++) {
            printf("#");
        }
        printf("\n");
    }
}

int main(void) {
    double *a = calc_graph();
    print_graph(a);

    // print_cos_graph(x)
    return 0;
}
