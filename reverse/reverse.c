
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h> // https://man7.org/linux/man-pages/man0/sys_stat.h.0p.html

struct Node {
	char *line;
	struct Node *next;
};

int main (int argc, char *argv[]) {
	char *line = NULL;
	size_t len = 0;
	struct Node *head = NULL;
	struct stat input;
	struct stat output;
	ino_t inputSt;
	dev_t inputDev;
	ino_t outputSt;
	dev_t outputDev;

	FILE *fileInput = stdin;
	FILE *fileOutput = stdout;

	// checks that arguments are valid
	if (argc > 3) {
		fprintf(stderr, "usage: reverse <input> <output> \n");
		exit(1);
	}
	// checks can it open input file
	if (argc >= 2) {
		fileInput = fopen(argv[1], "r");
		if (fileInput == NULL) {
			fprintf(stderr, "error: cannot open file '%s' \n", argv[1]);
			exit(1);
		}
	}
	// checks if the input and output file are the same
	if (argc == 3) {
		/* stat() to get info about the input and output files
		https://man7.org/linux/man-pages/man0/sys_stat.h.0p.html */
		int inputSame = stat(argv[1], &input);
		int outputSame = stat(argv[2], &output);

		// chekcs if there is input and prints error if cant open
		if(inputSame != 0) {
			fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
    		if (fileInput != stdin) {
        		fclose(fileInput);
    		}
    		exit(1);
		}
		if (outputSame == 0) {
			inputSt = input.st_ino;
			outputSt = output.st_ino;

			// compares and checks if the files are the same
			if (inputSt == outputSt) {
				inputDev = input.st_dev;
				outputDev = output.st_dev;
				if (inputDev == outputDev) {
					fprintf(stderr, "Input and output file must differ \n");
					if (fileInput != stdin) {
        				fclose(fileInput);
    				}
					exit(1);
				}
			}
		}
		// opens output file and checks if open is succesful
		fileOutput = fopen(argv[2], "w");
		if (fileOutput == NULL) {
        	if (fileInput != stdin) {
            fclose(fileInput);
        }
		fprintf(stderr, "error: cannot open file '%s' \n", argv[2]);
		exit(1);
		}
	}

	/*open input.txt file
	FILE *fileInput = fopen("input.txt", "r"); */

	/*check if can't open file
	if (fileInput == NULL) {
		fprintf(stderr, "cannot open file \n");
		return 1;
	} */

	// reads one line at time input.txt and add to linked list
	while (getline(&line, &len, fileInput) != -1) { // getline() reads lines
		struct Node *node = malloc(sizeof(struct Node)); // allocates memory for node
		// check if malloc failed
		if (node == NULL) {
			fprintf(stderr, "malloc failed \n");
			exit(1);
		}
		// string into new allocated memory loc
		node->line = strdup(line);
		// checks if failed
		if (node->line == NULL) {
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
			fprintf(fileOutput, "%s", head->line);
			struct Node *temp = head;
			head = head->next;
			free(temp->line);
			free(temp);
		}
	}
	// free memory and close
	free(line);

	if (fileInput != stdin) {
		fclose(fileInput);
	}
	if (fileOutput != stdout) {
		fclose(fileOutput);
	}
	return 0;
}
