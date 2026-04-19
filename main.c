#include <stdio.h>
#include "profile.h"
#include "cli.h"
#include "rng.h"
#include "print.h"


int main(int argc, char *argv[]) {
    print(argv);
    print(*argv);

    CliOptions args; 
    parse_args(argc, argv, &args);
    // char student_id[STUDENT_ID_LEN];
    // int num_items;
    // char output_file[OUTPUT_FILE_LEN];

    StudentProfile profile;
    generate_profile(args.student_id, &profile);
    // unsigned int seed;
    // double defect_prob;
    // double tolerance;
    // double min_spec;
    // double max_spec;
    // double type_ratio;

    rng_seed(profile.seed); // Seed the psudorandom number generator
    



    return 0;
}