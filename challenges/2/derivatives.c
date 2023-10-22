#include <math.h>
#include <stdio.h>
#include <stdlib.h>

int range = 100;
int graph_scale = 30;

double *calc_graph() {
    double *a = malloc(range * sizeof(double));

    int x_offset = range / 2;
    int scaling_factor = range / 20;
    for (int i = 0; i < range; i++) {
        double x = (double)(i - x_offset);
        double y = cos(x / scaling_factor);
        // double y = x / scaling_factor;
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

int main(void) {
    double *a = calc_graph();
    print_graph(a);

    // print_cos_graph(x)
    return 0;
}
