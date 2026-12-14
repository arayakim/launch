#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "checklist.h"

int main(int argc, char *argv[]) {
    int count = 0;
    char buffer[256] = {0};

    if (argc >= 2 && strcmp(argv[1], "-h") == 0) {
        printf("launch - just ask Egon how it works\n");
        return EXIT_SUCCESS;
    }

    FILE *input = stdin;

    if (argc >= 2) {
        input = fopen(argv[1], "r");

        if (input == NULL) {
            fprintf(stderr, "Could not open input\n");
            return EXIT_FAILURE;
        }
    }

    while (fgets(buffer, sizeof(buffer), input) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }

        count++;

        print_step(count, buffer);
    }

    int read_error = ferror(input);

    if (input != stdin) {
        fclose(input);
    }

    if (read_error) {
        fprintf(stderr, "Could not read input\n");
        return EXIT_FAILURE;
    }

    if (count == 0) {
        printf("No launch steps\n");
        return EXIT_FAILURE;
    }

    if (argc >= 3) {
        FILE *report = fopen(argv[2], "w");

        if (report == NULL) {
            fprintf(stderr, "Could not open report\n");
            return EXIT_FAILURE;
        }

        fprintf(report, "%d steps ready for launch\n", count);

        if (fclose(report) == EOF) {
            fprintf(stderr, "Could not save report\n");
            return EXIT_FAILURE;
        }
    }

    return EXIT_SUCCESS;
}
