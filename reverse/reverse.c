
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
	char *line;
	struct Node *next;
};
int main (void) {
	char *line = NULL;
	size_t len = 0;
	struct Node *head = NULL;

	// open input.txt file
	FILE *input = fopen("input.txt", "r");

	// check if can't open file
	if (input == NULL) {
		fprintf(stderr, "cannot open file \n");
		return 1;
	}

	// reads one line at time input.txt and add to linked list
	while (getline(&line, &len, input) != -1) { // getline() reads lines
		struct Node *node = malloc(sizeof(struct Node)); // allocates memory for node
		// check if malloc failed
		if (node == NULL) {
			fprintf(stderr, "malloc failed \n");
			exit(1);
		}

		if ((node->line = strdup(line)) == NULL) {
			fprintf(stderr, "malloc failed \n");
			free(node);
			exit(1);
		} else {
			// add new node to the list
			node->next = head;
			head = node;
		}
	}
	// prints input.txt lines in reversed order
	if (head != NULL) {
		while (head != NULL) {
			printf("%s", head->line);
			struct Node *temp = head;
			head = head->next;

			free(temp->line);
			free(temp);
		}
	}
	free(line);
	fclose(input);
	return 0;
}
