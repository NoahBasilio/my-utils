#include <stdio.h>

int main(int argc, char **argv) {
    if (argc == 1) {
        char userInput[256];
        while ((fgets(userInput, sizeof(userInput), stdin) != NULL)) {
            fputs(userInput, stdout);
        }
        fgets(userInput, sizeof(userInput), stdin);
        printf("%s", userInput);
    }

    if (argc == 2) {
        FILE *fp = fopen(argv[1], "r");
        if (fp == NULL) {
            perror("fopen");
            return 1;
        } else {
            fgetc(fp);
        }
        
    }

    return 0;
}