#include <stdio.h>
#include <string.h>

int main(int argc, char **argv) {
    bool lineNumOn = false;

    if (argc == 1) {
        char userInput[256];
        while ((fgets(userInput, sizeof(userInput), stdin) != NULL)) {
            fputs(userInput, stdout);
        }
    }

    if (argc > 1) {
        for (int j = 1; j < argc; j++) {
            if (strcmp(argv[j], "-n") == 0) {
                lineNumOn = true;
            }
        }
        for (int i = 1; i < argc; i++) {
            if (strcmp(argv[i], "-n") == 0) {
                continue;
            }
            FILE *fp = fopen(argv[i], "r");

            // Check if file exists
            if (fp == NULL) {
                printf("file '%s' doesn't exist or is locked\n", argv[i]);
                perror("fopen");
                printf("\n");
                continue;
            } else {
                int ch;
                int lineCount = 0;
                long sizeOfText;
                bool readOneChar = false;
                bool endLineFound = false;

                // Find num of lines in .txt
                while ((ch = fgetc(fp)) != EOF) {
                    if (ch != '\n') {
                        readOneChar = true;
                        endLineFound = false;
                    } else if (ch == '\n') {
                        endLineFound = true;
                        lineCount++;
                    }
                }
                if (readOneChar == true && endLineFound == false) {
                    lineCount++;
                }
                rewind(fp);

                // Find size of .txt
                if (fp != NULL) {
                    if (fseek(fp, 0, SEEK_END) != 0) {
                        perror("fseek");
                        fclose(fp);
                        continue;
                    }

                    if ((sizeOfText = ftell(fp)) == -1L) {
                        perror("ftell");
                        fclose(fp);
                        continue;
                    }
            
                    rewind(fp);
                } else {
                    printf("file '%s' doesn't exist or is locked\n", argv[i]);
                    perror("fopen");
                    fclose(fp);
                    continue;
                }

                // Print .txt stats
                printf("====== %s ======\n", argv[i]);
                printf("Lines: %d\n", lineCount);
                printf("Size: %ld\n", sizeOfText);
                printf("-------------------\n");

                int lineNum = 1;
                bool lineStart = true;

                // Print contents of .txt
                rewind(fp);
                if (fp != NULL) {
                    while ((ch = fgetc(fp)) != EOF){
                        if (lineStart) {
                            if (lineNumOn) {
                                printf("    %d ", lineNum);
                            }
                            printf("%c", ch);
                            lineStart = false;
                        } else if (ch == '\n') {
                            printf("%c", ch);
                            lineNum++;
                            lineStart = true;
                        } else {
                            printf("%c", ch);
                        }
                    }
                    fclose(fp);
                } else {
                    printf("file '%s' doesn't exist or is locked\n", argv[i]);
                    perror("fopen");
                    fclose(fp);
                    continue;
                }
            }
            printf("\n\n");
        }
    }

    return 0;
}