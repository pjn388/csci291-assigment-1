// std
#include <stdio.h>
#include <string.h>
#include <errno.h>

// provided

// mine
#include "report.h"


int write_report(const StudentProfile *profile, const CliOptions *args, const StatsData *stats) {
    FILE *outfile = fopen(args->output_file, "w");

    // File error checks I assume c doesnt natually handle this. 
    if (outfile == NULL) {
        fprintf(stderr, "FATAL: Failed to open '%s' for writing: %s\n", args->output_file, strerror(errno));
        return 1;
    }

    fprintf(outfile, "STUDENT_ID: %s\n", args->student_id);
    fprintf(outfile, "NUM_ITEMS: %d\n", args->num_items);
    fprintf(outfile, "SEED: %u\n", profile->seed);
    fprintf(outfile, "DEFECT_PROB: %.4f\n", profile->defect_prob);
    fprintf(outfile, "TOLERANCE: %.4f\n", profile->tolerance);
    fprintf(outfile, "MIN_SPEC: %.4f\n", profile->min_spec);
    fprintf(outfile, "MAX_SPEC: %.4f\n", profile->max_spec);
    fprintf(outfile, "TYPE_RATIO: %.4f\n", profile->type_ratio);
    fprintf(outfile, "TOTAL_DEFECTS: %d\n", stats->total_defects);
    fprintf(outfile, "DEFECT_RATE: %.4f\n", stats->defect_rate);
    fprintf(outfile, "MEAN_SPEC: %.4f\n", stats->mean_spec);
    fprintf(outfile, "STDDEV_SPEC: %.4f\n", stats->stddev_spec);
    fprintf(outfile, "COUNT_ROD: %d\n", stats->count_rod);
    fprintf(outfile, "COUNT_SHEET: %d\n", stats->count_sheet);
    fprintf(outfile, "DEFECT_ROD: %d\n", stats->defect_rod);
    fprintf(outfile, "DEFECT_SHEET: %d\n", stats->defect_sheet);

    fclose(outfile);

    return 0;
}







