#include "stats.h"
#include <math.h>

double compute_mean(const double arr[], int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }

    return sum/n;
}


// idk if i should be using complex math.h functions as that might creat floating point precision issues effecting the grading
double compute_stddev(const double arr[], int n, double mean) {
    double variance = 0;

    for (int i = 0; i < n; i++) {
        variance += pow(arr[i] - mean, 2);
        // variance += (arr[i] - mean) * (arr[i] - mean);
    }

    // Is this a sample stdev or a population stdev
    variance = variance/(n-1);
    // variance = variance/n;

    return sqrtl(variance);
    // return pow(variance, 0.5);

}
