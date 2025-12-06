#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <tgmath.h>

int main() {
    for (int i = 10; i; i--) {
        printf("%d\n", i);
    }
    // for (int i = 0; stop = 10; i < stop; i++) {

    // }

    // for (int i = 9; i <= 9; i--) {
    //     printf("%d\n", i);
    // }

    double const eps = 1E-2;
    double const a = 34.0;
    double x = 0.5;
    // do {
    //     x *= (2.0 - a * x);
    // } while (fabs(1.0 - a * x) >= eps);

    // while (true) {
    //     double prod = a * x;
    //     if (fabs(1.0 - prod) < eps) {
    //         break;
    //     }
    //     x *= (2.0 - prod);
    // }
    for (;;) {
        double prod = a * x;
        if (fabs(1.0 - prod) < eps) {
            break;
        }
        x *= (2.0 - prod);
    }
}
