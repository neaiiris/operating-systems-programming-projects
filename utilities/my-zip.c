#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    int counter = 0;
    int prevChar = 0;
    int currChar;
    size_t sizeInt;
    size_t sizeChar;
    FILE * fp;
    // checks that there is file
    if (argc < 2) {
        printf("my-zip: file1 [file2 ...]\n");
        return 1;
    }
    int i = 1;
    // whileloop all files given in cmd
    while (i < argc) {
        // open file read binary
        fp = fopen(argv[i], "rb");
        // check if can open file
        if (fp == NULL) {
            printf("my-zip: cannot open file\n");
            return 1;
        }
        // read file characters
        for (currChar = fgetc(fp); currChar != EOF; currChar = fgetc(fp)) {
            // storing the first char
            if (counter == 0) {
                prevChar = currChar;
                counter = 1;
            }
            else if (currChar == prevChar) {
                counter = counter + 1;
            }   else {
                // write characters
                sizeInt = fwrite(&counter, sizeof(int), 1, stdout);
                sizeChar = fwrite(&prevChar, sizeof(char), 1, stdout);

                // checks if fswrite() was successful
                if (sizeInt != 1) {
                    fclose(fp);
                    return 1;
                }
                if (sizeChar != 1) {
                    fclose(fp);
                    return 1;
                }
                // count for new character
                if (currChar != prevChar) {
                    prevChar = currChar;
                    counter = 1;
                }
            }
        }
    fclose(fp);
    i = i + 1;
    }
    // write last character
    if (counter > 0) {
        sizeInt = fwrite(&counter, sizeof(int), 1, stdout);
        sizeChar = fwrite(&prevChar, sizeof(char), 1, stdout);
    }
    return 0;
}