#include <stdlib.h>
#include <stdio.h>

int main() {
	double A[5] = {
		9.0,
		2.9,
		3.E+25,
		.00007,
	};

	for (size_t i = 0; i < 5; i++) {
		printf("element_%zu_is_%g,_\tits_square_is_%g\n",
		i,
		A[i],
		A[i]*A[i]);
	}

	return EXIT_SUCCESS;
}
