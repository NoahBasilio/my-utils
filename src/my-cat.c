#include <stdio.h>
#include <string.h>
#include <stdbool.h>

int main(int argc, char **argv) {
    bool lineNumOn = false;
    bool statsOn = false;
    bool colorOn = false;

    if (argc == 1) {
        char userInput[512];
        while ((fgets(userInput, sizeof(userInput), stdin) != NULL)) {
            fputs(userInput, stdout);
        }
        return 0;
    }

    if (argc > 1) {
        if (argc == 2 && strcmp(argv[1], "-n") == 0) {
            int lineNumEcho = 1;
            char userInput[512];
            while ((fgets(userInput, sizeof(userInput), stdin) != NULL)) {
                printf("%d ", lineNumEcho);
                fputs(userInput, stdout);
                lineNumEcho++;
            }
        }
        for (int j = 1; j < argc; j++) {
            if (strcmp(argv[j], "-n") == 0) {
                lineNumOn = true;
            } else if (strcmp(argv[j], "-stats") == 0) {
                statsOn = true;
            } else if (strcmp(argv[j], "-color") == 0) {
                colorOn = true;
            }
        }
        for (int i = 1; i < argc; i++) {
            if (strcmp(argv[i], "-n") == 0) {
                continue;
            }
            if (strcmp(argv[i], "-stats") == 0) {
                continue;
            }
            if (strcmp(argv[i], "-color") == 0) {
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
                if (colorOn) printf("====== \033[33m%s\033[0m ======\n", argv[i]); else printf("====== %s ======\n", argv[i]); 
                if (statsOn) {
                    if (colorOn) {
                        printf("\033[33mLines:\033[0m %d\n", lineCount);
                        printf("\033[33mSize:\033[0m %ld\n", sizeOfText);
                    } else {
                        printf("Lines: %d\n", lineCount);
                        printf("Size: %ld\n", sizeOfText);
                    }
                    printf("-------------------\n");
                }

                int lineNum = 1;
                bool lineStart = true;

                // Print contents of .txt
                rewind(fp);
                while ((ch = fgetc(fp)) != EOF){
                    if (lineStart) {
                        if (lineNumOn) {
                            if (colorOn) {
                                printf("    \033[32m%d\033[0m ", lineNum);
                            } else {
                                printf("    %d ", lineNum);
                            }
                        }
                        if (ch == '\n') {
                            lineStart = true;
                            lineNum++;
                            putchar(ch);
                            continue;
                        }
                        putchar(ch);
                        lineStart = false;
                    } else if (ch == '\n') {
                        putchar(ch);
                        lineNum++;
                        lineStart = true;
                    } else {
                        putchar(ch);
                    }
                }
                fclose(fp);
            }
            printf("\n\n");
        }
    }

    return 0;
}