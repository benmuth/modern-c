#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>

int main(void) {
	double A[5] = {
		[0] = 9.0,
		[1] = 2.9,
		[4] = 3.E+25,
		[3] = .00007,
	};

	double B[4] = {
		3.0,
		[3] = 4.0,
	};

	for (size_t i = 0; i < 5; i++) {
		printf("element_%zu_is_%g,_\tits_square_is_%g\n",
		i,
		A[i],
		A[i]*A[i]);
	}
	printf("\n");
	
	for (size_t i = 0; i < 3; i++) {
		printf("element_%zu_is_%g,_\tits_square_is_%g\n",
		i,
		B[i],
		B[i]*B[i]);
	}

	return EXIT_SUCCESS;
}
