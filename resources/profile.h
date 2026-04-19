#ifndef STEELSIM_PROFILE_H
#define STEELSIM_PROFILE_H

typedef struct {
    unsigned int seed;   /* must be used with rng_seed() */
    double defect_prob;
    double tolerance;
    double min_spec;
    double max_spec;
    double type_ratio;
} StudentProfile;

void generate_profile(const char *student_id, StudentProfile *profile);

#endif
