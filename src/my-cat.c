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
                perror(argv[i]);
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
                    } else {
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
                }

                // Print .txt stats
                printf("====== \033[33m%s\033[0m ======\n", argv[i]);
                printf("\033[33mLines:\033[0m %d\n", lineCount);
                printf("\033[33mSize:\033[0m %ld\n", sizeOfText);
                printf("-------------------\n");

                int lineNum = 1;
                bool lineStart = true;

                // Print contents of .txt
                rewind(fp);
                while ((ch = fgetc(fp)) != EOF){
                    if (lineStart) {
                        if (lineNumOn) {
                            printf("    \033[32m%d\033[0m ", lineNum);
                        }
                        if (ch == '\n') {
                            lineStart = true;
                            lineNum++;
                            printf("%c", ch);
                            continue;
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
            }
            printf("\n\n");
        }
    }

    return 0;
}