#ifndef STEELSIM_REPORT_H
#define STEELSIM_REPORT_H

#include "cli.h"
#include "profile.h"
#include "stats.h"

int write_report(const StudentProfile *profile, const CliOptions *args, const StatsData *stats);

#endif
