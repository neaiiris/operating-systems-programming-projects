#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
    // initialize variables
    char *line = NULL;
    size_t len = 0;
    // check if there is search term
    if (argc < 2) {
        printf("my-grep: searchterm [file ...]\n");
        return 1;
    }

    // storing the searchterm
    char *searchterm = argv[1];
    // if there is no file, then read input
    if (argc == 2) {
        while (getline(&line, &len, stdin) != -1) {
            if (strstr(line, searchterm) != NULL) {
                printf("%s", line); // print file lines
            }
        }
    } else {
        // loop all files that are given cmd
        for (int i = 2; i < argc; i++) {
            FILE *fp = fopen(argv[i], "r");
            if (fp == NULL) {
                printf("my-grep: cannot open file\n");
                free(line);
                return 1;
            }
            // read file line by line
            while (getline(&line, &len, fp) != -1) {
                 if (strstr(line, searchterm) != NULL) {
                    printf("%s", line); // print file lines if not null
                 }
            }
            fclose(fp); // close file
        }
    }
    free(line);
    return 0; // returns 0 -> succesfull execution
}