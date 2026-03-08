#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("usage: %s [-c|-w] enter the file name:\n", argv[0]);
        return 1;
    }

    const char *param = argv[1];
    const char *filename = argv[2];

    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Failed to open the file!");
        return 1;
    }

    if (strcmp(param, "-c") == 0) {
        int count = 0;
        int ch;
        while ((ch = fgetc(fp)) != EOF) {
            count++;
        }
        printf("Character count: %d\n", count);
    } else if (strcmp(param, "-w") == 0) {
        int count = 0;
        int in_word = 0;
        int ch;
        while ((ch = fgetc(fp)) != EOF) {
            if (isspace(ch) || ch == ',') {
                in_word = 0;
            } else {
                if (in_word == 0) {
                    count++;
                    in_word = 1;
                }
            }
        }
        printf("Word count: %d\n", count);
    } else {
        printf("Invalid parameter: %s，only -c or -w are allowed\n", param);
        fclose(fp);
        return 1;
    }

    fclose(fp);
    return 0;
}