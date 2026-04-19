#ifndef STEELSIM_STATS_H
#define STEELSIM_STATS_H

double compute_mean(const double arr[], int n);
double compute_stddev(const double arr[], int n, double mean);

typedef struct {
    int total_defects;
    int count_rod;
    int count_sheet;
    int defect_rod;
    int defect_sheet;
    double defect_rate;
    double mean_spec;
    double stddev_spec;
} StatsData;




#endif
