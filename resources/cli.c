#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "cli.h"

#define DEFAULT_NUM_ITEMS 100
#define MIN_NUM_ITEMS 20
#define MAX_NUM_ITEMS 300
#define DEFAULT_OUTPUT_FILE "report.txt"

static int is_valid_student_id(const char *s) {
    size_t i;

    if (s == NULL || s[0] == '\0') {
        return 0;
    }

    for (i = 0; s[i] != '\0'; i++) {
        if (!isdigit((unsigned char)s[i])) {
            return 0;
        }
    }

    return 1;
}

static int parse_positive_int(const char *s, int *value) {
    char *endptr;
    long v;

    if (s == NULL || s[0] == '\0' || value == NULL) {
        return -1;
    }

    v = strtol(s, &endptr, 10);
    if (*endptr != '\0' || v <= 0 || v > 1000000L) {
        return -1;
    }

    *value = (int)v;
    return 0;
}

void print_usage(const char *prog_name) {
    fprintf(stderr,
            "Usage: %s -id <student_id> [-n <num_items>] [-o <output_file>]\n"
            "\n"
            "Required:\n"
            "  -id <student_id>    Numeric student ID\n"
            "\n"
            "Optional:\n"
            "  -n <num_items>      Number of items to simulate (%d to %d, default %d)\n"
            "  -o <output_file>    Report filename (default: %s)\n",
            prog_name,
            MIN_NUM_ITEMS, MAX_NUM_ITEMS,
            DEFAULT_NUM_ITEMS,
            DEFAULT_OUTPUT_FILE);
}

int parse_args(int argc, char *argv[], CliOptions *opts) {
    int i;
    int seen_id = 0;

    if (opts == NULL) {
        return -1;
    }

    opts->student_id[0] = '\0';
    opts->num_items = DEFAULT_NUM_ITEMS;
    snprintf(opts->output_file, sizeof(opts->output_file), "%s", DEFAULT_OUTPUT_FILE);

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-id") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "Error: missing value after -id\n");
                return -1;
            }
            if (!is_valid_student_id(argv[i + 1])) {
                fprintf(stderr, "Error: student ID must contain digits only\n");
                return -1;
            }
            snprintf(opts->student_id, sizeof(opts->student_id), "%s", argv[i + 1]);
            seen_id = 1;
            i++;
        } else if (strcmp(argv[i], "-n") == 0) {
            int n;
            if (i + 1 >= argc) {
                fprintf(stderr, "Error: missing value after -n\n");
                return -1;
            }
            if (parse_positive_int(argv[i + 1], &n) != 0) {
                fprintf(stderr, "Error: invalid value for -n\n");
                return -1;
            }
            if (n < MIN_NUM_ITEMS || n > MAX_NUM_ITEMS) {
                fprintf(stderr, "Error: num_items must be between %d and %d\n", MIN_NUM_ITEMS, MAX_NUM_ITEMS);
                return -1;
            }
            opts->num_items = n;
            i++;
        } else if (strcmp(argv[i], "-o") == 0) {
            if (i + 1 >= argc) {
                fprintf(stderr, "Error: missing value after -o\n");
                return -1;
            }
            snprintf(opts->output_file, sizeof(opts->output_file), "%s", argv[i + 1]);
            i++;
        } else {
            fprintf(stderr, "Error: unknown argument '%s'\n", argv[i]);
            return -1;
        }
    }

    if (!seen_id) {
        fprintf(stderr, "Error: -id is required\n");
        return -1;
    }

    return 0;
}
