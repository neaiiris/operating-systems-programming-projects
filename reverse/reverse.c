
#include <stdio.h>
#include <stdlib.h>

int main (void) {
	char *line = NULL;
	size_t len = 0;
	// open input.txt file
	FILE *input = fopen("input.txt", "r");

	if (input == NULL) {
		fprintf(stderr, "cannot open file");
		return 1;
	}
	// print one line at time
	while (getline(&line, &len, input) != -1) {
		printf("%s", line);
	}

	free(line);
	fclose(input);
	return 0;
}
