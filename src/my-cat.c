#include <stdio.h>

int main(int argc, char **argv) {
    if (argc == 1) {
        char userInput[256];
        fgets(userInput, sizeof(userInput), stdin);
        printf("%s", userInput);
    }

    if (argc == 2) {
        printf("WORKS");
    }

    return 0;
}

bool fileExists(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp != NULL) {
        fclose(fp);
        return true;
    }
    return false;
}