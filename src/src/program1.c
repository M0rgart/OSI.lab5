#include "gcf.h"
#include "translation.h"
#include <stdio.h>

static void usage(void) {
    fprintf(stderr,
        "Commands:\n"
        "0 (switch method)\n"
        "1 A B (GCF)\n"
        "2 X (translation)\n");
}

int main(int argc, char **argv) {
    (void)argv;

    if (argc != 1) {
        usage();
        return 1;
    }

    int method = 1;

    SetGcfMethod(method);
    SetTranslationMethod(method);

    char line[256];
    int status = 0;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        int command;
        char extra;

        if (sscanf(line, "%d", &command) != 1) {
            if (line[0] != '\n' && line[0] != '\0') {
                fprintf(stderr, "Invalid command.\n");
                status = 1;
            }
            continue;
        }

        if (command == 0) {
            if (sscanf(line, "%d %c", &command, &extra) != 1) {
                fprintf(stderr, "Invalid command. Use: 0\n");
                status = 1;
                continue;
            }

            method = method == 1 ? 2 : 1;

            SetGcfMethod(method);
            SetTranslationMethod(method);

            printf("Method: %d\n", method);

        } else if (command == 1) {
            int a, b;

            if (sscanf(line, "%d %d %d %c",
                       &command, &a, &b, &extra) != 3) {
                fprintf(stderr, "Invalid command. Use: 1 A B\n");
                status = 1;
                continue;
            }

            int result = GCF(a, b);

            if (result < 0) {
                fprintf(stderr,
                        "GCF arguments must be non-negative.\n");
                status = 1;
                continue;
            }

            printf("GCF: %d\n", result);

        } else if (command == 2) {
            long value;

            if (sscanf(line, "%d %ld %c",
                       &command, &value, &extra) != 2) {
                fprintf(stderr, "Invalid command. Use: 2 X\n");
                status = 1;
                continue;
            }

            printf("Base %d: %s\n",
                   method == 1 ? 2 : 3,
                   translation(value));

        } else {
            fprintf(stderr, "Unknown command.\n");
            status = 1;
        }
    }

    return status;
}