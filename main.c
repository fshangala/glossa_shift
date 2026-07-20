#include "glossa_shift.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_usage(const char* prog) {
    printf("GlossaShift Cipher Command-Line Interface\n\n");
    printf("Usage (Command-line arguments):\n");
    printf("  %s -e <message> -s <shift>    Encode a message\n", prog);
    printf("  %s -d <message> -s <shift>    Decode a message\n", prog);
    printf("  %s -e - -s <shift>            Encode a message from stdin (piping)\n", prog);
    printf("  %s -d - -s <shift>            Decode a message from stdin (piping)\n", prog);
    printf("  %s -h, --help                 Show this help menu\n\n", prog);
    printf("Usage (Interactive mode):\n");
    printf("  Run the program without arguments to start the interactive prompt.\n");
}

void trim_newline(char* str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

char* read_all_stdin() {
    size_t size = 1024;
    size_t len = 0;
    char* buf = malloc(size);
    if (!buf) return NULL;

    int c;
    while ((c = fgetc(stdin)) != EOF) {
        if (len + 1 >= size) {
            size *= 2;
            char* new_buf = realloc(buf, size);
            if (!new_buf) {
                free(buf);
                return NULL;
            }
            buf = new_buf;
        }
        buf[len++] = (char)c;
    }
    buf[len] = '\0';
    return buf;
}

void run_interactive() {
    char mode[10] = {0};
    char shift_str[20] = {0};
    char message[4096] = {0};
    int shift = 0;

    printf("==========================================\n");
    printf("   GlossaShift Cipher Terminal Interface   \n");
    printf("==========================================\n\n");

    while (1) {
        printf("Select Mode ([E]ncode, [D]ecode, [Q]uit): ");
        if (!fgets(mode, sizeof(mode), stdin)) break;
        trim_newline(mode);

        if (mode[0] == 'q' || mode[0] == 'Q') {
            printf("Goodbye!\n");
            break;
        }

        if (mode[0] != 'e' && mode[0] != 'E' && mode[0] != 'd' && mode[0] != 'D') {
            printf("[ERROR] Invalid mode. Choose E, D, or Q.\n\n");
            continue;
        }

        printf("Enter Shift Value (integer): ");
        if (!fgets(shift_str, sizeof(shift_str), stdin)) break;
        shift = atoi(shift_str);

        printf("Enter Message: ");
        if (!fgets(message, sizeof(message), stdin)) break;
        trim_newline(message);

        char* result = NULL;
        if (mode[0] == 'e' || mode[0] == 'E') {
            result = glossashift(message, shift);
            printf("\n--- Encoded Output ---\n%s\n----------------------\n\n", result);
        } else {
            result = glossashift_decode(message, shift);
            printf("\n--- Decoded Output ---\n%s\n----------------------\n\n", result);
        }
        
        if (result) {
            glossashift_free(result);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc == 1) {
        run_interactive();
        return 0;
    }

    char* mode = NULL;
    char* message = NULL;
    int shift = 0;
    int shift_set = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        } else if (strcmp(argv[i], "-e") == 0 || strcmp(argv[i], "--encode") == 0) {
            mode = "encode";
            if (i + 1 < argc && argv[i + 1][0] != '-') {
                message = argv[++i];
            }
        } else if (strcmp(argv[i], "-d") == 0 || strcmp(argv[i], "--decode") == 0) {
            mode = "decode";
            if (i + 1 < argc && argv[i + 1][0] != '-') {
                message = argv[++i];
            }
        } else if (strcmp(argv[i], "-s") == 0 || strcmp(argv[i], "--shift") == 0) {
            if (i + 1 < argc) {
                shift = atoi(argv[++i]);
                shift_set = 1;
            } else {
                fprintf(stderr, "[ERROR] Missing shift value after %s\n", argv[i]);
                return 1;
            }
        } else if (strcmp(argv[i], "-m") == 0 || strcmp(argv[i], "--message") == 0) {
            if (i + 1 < argc) {
                message = argv[++i];
            } else {
                fprintf(stderr, "[ERROR] Missing message after %s\n", argv[i]);
                return 1;
            }
        } else {
            // Positional argument as message if not set yet
            if (!message) {
                message = argv[i];
            }
        }
    }

    if (!mode) {
        fprintf(stderr, "[ERROR] Mode (-e or -d) is required in command-line mode.\n");
        print_usage(argv[0]);
        return 1;
    }

    if (!shift_set) {
        fprintf(stderr, "[ERROR] Shift value (-s <integer>) is required.\n");
        print_usage(argv[0]);
        return 1;
    }

    char* stdin_message = NULL;
    if (!message || strcmp(message, "-") == 0) {
        stdin_message = read_all_stdin();
        if (!stdin_message) {
            fprintf(stderr, "[ERROR] Failed to read from stdin.\n");
            return 1;
        }
        message = stdin_message;
    }

    char* result = NULL;
    if (strcmp(mode, "encode") == 0) {
        result = glossashift(message, shift);
    } else {
        result = glossashift_decode(message, shift);
    }

    if (result) {
        printf("%s", result); // Output directly (without extra \n if message has one or is piped)
        glossashift_free(result);
    } else {
        fprintf(stderr, "[ERROR] Encryption/Decryption failed.\n");
        if (stdin_message) free(stdin_message);
        return 1;
    }

    if (stdin_message) {
        free(stdin_message);
    }

    return 0;
}
