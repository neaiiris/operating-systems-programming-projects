#include <stdio.h>
#include <stdlib.h>

int main (int argc, char *argv[]) {
    // loop and read all the given files
    for (int i = 1; i < argc; i++) {
        FILE *file_cat = fopen(argv[i], "r");
        if (file_cat == NULL) { // if can't open file it prints error and exit
            printf("my-cat: cannot open file\n");
            exit(1);
        }
        // temporary storage
        char buffer[1000];
        // reads the file
        while (fgets(buffer, sizeof(buffer), file_cat) != NULL) {
            printf("%s", buffer); // prints the file lines
        }
        fclose(file_cat); // close the file
    }
    return 0; // returns 0 -> successful execution
}