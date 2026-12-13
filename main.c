#include <stdio.h>
#include <string.h>
#include "checklist.h"

int main(void) {
    int count = 0;
    char buffer[256] = {0};

    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }

        count++;

        print_step(count, buffer);
    }

  return 0;
}
