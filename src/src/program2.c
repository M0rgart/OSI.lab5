#include <windows.h>
#include <stdio.h>
#include <string.h>

typedef void (*set_method_fn)(int);
typedef int (*gcf_fn)(int, int);
typedef char *(*translation_fn)(long);

static int current_method = 1;
static HMODULE gcf_library;
static HMODULE translation_library;
static set_method_fn set_gcf_method;
static gcf_fn gcf;
static set_method_fn set_translation_method;
static translation_fn translate;

static void usage(const char *name) {
    fprintf(stderr, "Usage: %s\nCommands: 0, 1 A B (GCF), 2 X (translation)\n", name);
}

static int load_gcf(void) {
    if (gcf != NULL) return 1;

    HMODULE library = LoadLibraryA(".\\gcf.dll");
    if (library == NULL) {
        fprintf(stderr, "Could not load gcf.dll (Windows error %lu).\n",
                (unsigned long)GetLastError());
        return 0;
    }

    FARPROC method_address = GetProcAddress(library, "SetGcfMethod");
    FARPROC function_address = GetProcAddress(library, "GCF");
    if (method_address == NULL) {
        fprintf(stderr, "Function SetGcfMethod not found in gcf.dll.\n");
    } else if (function_address == NULL) {
        fprintf(stderr, "Function GCF not found in gcf.dll.\n");
    }
    if (method_address == NULL || function_address == NULL) {
        FreeLibrary(library);
        return 0;
    }

    memcpy(&set_gcf_method, &method_address, sizeof(set_gcf_method));
    memcpy(&gcf, &function_address, sizeof(gcf));
    gcf_library = library;
    set_gcf_method(current_method);
    return 1;
}

static int load_translation(void) {
    if (translate != NULL) return 1;

    HMODULE library = LoadLibraryA(".\\translation.dll");
    if (library == NULL) {
        fprintf(stderr, "Could not load translation.dll (Windows error %lu).\n",
                (unsigned long)GetLastError());
        return 0;
    }

    FARPROC method_address = GetProcAddress(library, "SetTranslationMethod");
    FARPROC function_address = GetProcAddress(library, "translation");
    if (method_address == NULL) {
        fprintf(stderr, "Function SetTranslationMethod not found in translation.dll.\n");
    } else if (function_address == NULL) {
        fprintf(stderr, "Function translation not found in translation.dll.\n");
    }
    if (method_address == NULL || function_address == NULL) {
        FreeLibrary(library);
        return 0;
    }

    memcpy(&set_translation_method, &method_address, sizeof(set_translation_method));
    memcpy(&translate, &function_address, sizeof(translate));
    translation_library = library;
    set_translation_method(current_method);
    return 1;
}

int main(int argc, char **argv) {
    if (argc != 1) {
        usage(argv[0]);
        return 1;
    }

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
                fprintf(stderr, "Invalid command.\n");
                status = 1;
                continue;
            }
            current_method = current_method == 1 ? 2 : 1;
            if (set_gcf_method != NULL) set_gcf_method(current_method);
            if (set_translation_method != NULL) set_translation_method(current_method);
            printf("Method: %d\n", current_method);
        } else if (command == 1) {
            int a, b;
            if (sscanf(line, "%d %d %d %c", &command, &a, &b, &extra) != 3) {
                fprintf(stderr, "Invalid command. Use: 1 A B\n");
                status = 1;
                continue;
            }
            if (!load_gcf()) {
                status = 1;
                continue;
            }
            int result = gcf(a, b);
            if (result < 0) {
                fprintf(stderr, "GCF arguments must be non-negative.\n");
                status = 1;
                continue;
            }
            printf("GCF: %d\n", result);
        } else if (command == 2) {
            long value;
            if (sscanf(line, "%d %ld %c", &command, &value, &extra) != 2) {
                fprintf(stderr, "Invalid command. Use: 2 X\n");
                status = 1;
                continue;
            }
            if (!load_translation()) {
                status = 1;
                continue;
            }
            printf("Base %d: %s\n", current_method == 1 ? 2 : 3, translate(value));
        } else {
            fprintf(stderr, "Unknown command.\n");
            status = 1;
        }
    }

    if (gcf_library != NULL) FreeLibrary(gcf_library);
    if (translation_library != NULL) FreeLibrary(translation_library);
    return status;
}
