// std

// provided
#include "profile.h"
#include "cli.h"
#include "report.h"
#include "rng.h"

// mine
#include "simulate.h"
#include "stats.h"

int main(int argc, char *argv[]) {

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


    // Generate items and update their defects
    Item items[args.num_items];

    double specs[args.num_items];
    int count_rod = 0;
    int count_sheet = 0;
    int defect_rod = 0;
    int defect_sheet = 0;

    for (int i = 0; i < args.num_items; i++) {

        // These 2 calls shopudl make 3 total rng calls in the correct order
        items[i] = generate_item(i, &profile);
        items[i].defect = check_defect(&items[i], &profile);


        specs[i] = items[i].spec;

         // item and defect counting
         if (items[i].type == ROD) {
            count_rod ++;
             if (items[i].defect > 0) {
                defect_rod ++;
             }
         } else {
            count_sheet ++;
             if (items[i].defect > 0) {
                defect_sheet ++;
             }
         }
    }

    // Compute statistics
    double mean = compute_mean(specs, args.num_items);

    StatsData stats = {
        .total_defects = defect_rod + defect_sheet,
        .count_rod = count_rod,
        .count_sheet = count_sheet,
        .defect_rod = defect_rod,
        .defect_sheet = defect_sheet,
        .defect_rate = (double)(defect_rod + defect_sheet)/args.num_items,
        .mean_spec = mean,
        .stddev_spec = compute_stddev(specs, args.num_items, mean),
    };

    // Report
    return write_report(&profile, &args, &stats); // will give exit code if report writing fails
}



 