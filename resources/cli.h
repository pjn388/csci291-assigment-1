#ifndef STEELSIM_CLI_H
#define STEELSIM_CLI_H

#define OUTPUT_FILE_LEN 256
#define STUDENT_ID_LEN 64

typedef struct {
    char student_id[STUDENT_ID_LEN];
    int num_items;
    char output_file[OUTPUT_FILE_LEN];
} CliOptions;

int parse_args(int argc, char *argv[], CliOptions *opts);
void print_usage(const char *prog_name);

#endif
