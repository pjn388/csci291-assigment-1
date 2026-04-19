#ifndef STEELSIM_SIMULATE_H
#define STEELSIM_SIMULATE_H

#include "profile.h" // Need StudentProfile

typedef enum {
    ROD = 0,
    SHEET = 1
} ProductType;

typedef enum {
    NO_DEFECT = 0,
    DIMENSIONAL_DEFECT = 1,
    RANDOM_DEFECT = 2,
    BOTH_DEFECTS = 3
} DefectType;

typedef struct {
    int id;
    ProductType type;
    double spec;
    DefectType defect;
} Item;

Item generate_item(int id, const StudentProfile *profile);
int check_defect(Item *item, const StudentProfile *profile);

#endif
