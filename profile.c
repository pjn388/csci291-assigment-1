#include <stddef.h>
#include <stdint.h>

#include "profile.h"

static uint32_t fnv1a_hash(const char *s) {
    uint32_t hash = 2166136261u;
    size_t i;

    for (i = 0; s[i] != '\0'; i++) {
        hash ^= (unsigned char)s[i];
        hash *= 16777619u;
    }

    return hash;
}

static double map_to_range(uint32_t value, double lo, double hi) {
    double t = (double)value / (double)UINT32_MAX;
    return lo + (hi - lo) * t;
}

void generate_profile(const char *student_id, StudentProfile *profile) {
    uint32_t base, h2, h3, h4, h5, h6;
    double span;

    if (student_id == NULL || profile == NULL) {
        return;
    }

    base = fnv1a_hash(student_id);
    h2 = base ^ 0x9E3779B9u;
    h3 = base ^ 0x85EBCA6Bu;
    h4 = base ^ 0xC2B2AE35u;
    h5 = base ^ 0x27D4EB2Fu;
    h6 = base ^ 0x165667B1u;

    profile->seed = (unsigned int)(base | 1u);
    profile->defect_prob = map_to_range(h2, 0.04, 0.12);
    profile->tolerance = map_to_range(h3, 0.03, 0.08); // Check what version of this line we are expected to use instructions have 
    profile->min_spec = map_to_range(h4, 5.0, 12.0);
    span = map_to_range(h5, 8.0, 18.0);
    profile->max_spec = profile->min_spec + span;
    profile->type_ratio = map_to_range(h6, 0.35, 0.65);
}
