#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int range = 100;
int graph_scale = 30;

double *calc_graph(double (*f)(double), int scaling_factor) {
    double *a = malloc(range * sizeof(double));

    int x_offset = range / 2;
    for (int i = 0; i < range; i++) {
        double x = (double)(i - x_offset);
        double y = f(x / scaling_factor);
        a[i] = y;
    }

    return a;
}

double derivative(double (*f)(double), double x) {
    double h = 0.1;
    return (f(x + h) - f(x - h)) / (2 * h);
}

double *calc_graph_derivative(double (*f)(double), int scaling_factor) {
    double *a = malloc(range * sizeof(double));

    int x_offset = range / 2;
    for (int i = 0; i < range; i++) {
        double x = (double)(i - x_offset);
        double y = derivative(f, (x / scaling_factor));
        a[i] = y;
    }

    return a;
}

void print_graph(double a[]) {
    for (int i = 0; i < range; i++) {
        int y_val = (int)floor(a[i] * graph_scale);
        if (i == range / 2) {
            printf("-----------------------------------------------------------"
                   "-------------------");
            printf("\n");
            continue;
        }
        // printf("normal val: %f \t scaled val: %d\n", a[i], y_val);
        for (int j = -graph_scale; j < graph_scale; j++) {
            // printf("j: %d", j);
            if (j == 0) {
                printf("|");
            } else if (j < y_val || j > y_val) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

double my_cos(double x) {
    return cos(x);
}

double my_squared(double x) {
    return pow(x, 2);
}

int main(void) {
    int scaling_factor = range / 2;
    double (*f)(double x);
    f = my_squared;

    // TODO: calc original graph and derivative on top of each other
    double *a = calc_graph_derivative(f, scaling_factor);
    print_graph(a);

    // print_cos_graph(x)
    return 0;
}
