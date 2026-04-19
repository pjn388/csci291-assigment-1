// std
#include <math.h>

// provided
#include "rng.h"

// mine
#include "simulate.h"


Item generate_item(int id, const StudentProfile *profile) {
    Item item;

    item.id = id;

    // rand call to gen product type (I assuemt this is how u want selection done)
    item.type = (rng_uniform01() < profile->type_ratio) ? ROD : SHEET;

    // rand call to gen spec
    double a = profile->min_spec;
    double b = profile->max_spec;
    item.spec = a + (b-a) * rng_uniform01();

    // I dont like that we can't do defect checks here as we have to split the rng calls. This is completely unessasary abstraction.

    return item;
}

int check_defect(Item *item, const StudentProfile *profile) {
    int defect = NO_DEFECT; // set default defect state

    // Check for dimensional defect
    if (fabs(item->spec - round(item->spec)) > profile->tolerance) {
        defect += DIMENSIONAL_DEFECT;
    }

    // Check for random defect
    if (rng_uniform01() < profile->defect_prob) {
        // Not extensible to other defects with changing enum def. But writing this comment took more time than a fix would take. This is a hidden fizz-buzz variable assignment problem but i can sidestep cos math go brrr
        defect += DIMENSIONAL_DEFECT;
        // traditional boring solution
        // if (defect == DIMENSIONAL_DEFECT) {
        //     defect = BOTH_DEFECTS;
        // } else {
        //     defect = DIMENSIONAL_DEFECT;
        // }
    }

    return defect;
}


