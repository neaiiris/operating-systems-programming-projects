#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    int counter;
    char charc;
    int k = 0;
    size_t size;
    // check that there is file
    if (argc < 2) {
        printf("my-unzip: file1 [file2 ...]\n");
        return 1;
    }
    // forloop all files that are given in cmd
    for (int i = 1; i < argc; i++) {
        // open file with read binary
        FILE *fp = fopen(argv[i], "rb");
        // check that the file opens
        if (fp == NULL) {
            printf("my-unzip: cannot open file\n");
            return 1;
        }
        // read and print characters
         while (1) {
            size = fread(&counter, sizeof(int), 1, fp);
            if (size != 1) {
                break;
            }
            size = fread(&charc, sizeof(char), 1, fp);
            if (size != 1) {
                fclose(fp);
                return 1;
            }
            k = 0;
            while (k < counter) {
                printf("%c", charc);
                k++;
            }
         }
        fclose(fp);
    }
    return 0;
}