#include <math.h>
#include <stdio.h>
#include <stdlib.h>

double calc_pi(int num_digits) {
    if (num_digits > 7) {
        printf("too many digits!\n");
        return 0;
    }

    double second_term = 1.0 / 239.0;
    double pi = 16 * atan(0.2) - atan(second_term);
    return pi;
}

int main(void) {
    double pi = calc_pi(4);
    printf("pi: %f\n", pi);
}
