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

    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }

        count++;

        print_step(count, buffer);
    }

    if (count == 0) {
        printf("No launch steps\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
