CSCI291 Programming for Engineers
Assignment 1
SteelSim: Personalised Production Simulation
Instructor: Professor Philip O. Ogunbona
School of Computing and IT, UOW
Released: March 30, 2026; Due: April 17, 2026
1. Engineering Context and Motivation
Modern manufacturing systems rely on simulation to understand variability in production pro-
cesses. In industrial environments such as steel rolling mills, products are manufactured under
uncertainty due to material variation, machine tolerances, and stochastic process defects. En-
gineers use simulation models to estimate defect rates, evaluate process stability, and support
quality-control decisions before changes are introduced on the factory floor.
In this assignment, you will implement a simplified production simulation in C. Each student
will operate under a unique process profile derived from their student ID. This reflects a realistic
engineering setting in which different production lines, machines, or operating conditions lead
to slightly different process behaviour.
2. Learning Outcomes
By completing this assignment, you will demonstrate:
• modular program design in C using multiple source files;
• correct use of pointers and pass-by-value semantics;
• understanding of arrays and array decay;
• use of struct and enum;
• implementation of stochastic simulation;
• computation of statistical measures;
• compilation and linking of user-defined modules.
3. Overview of the Simulation
You will simulate the production of N items. Each item:
• belongs to a product type;
• has a generated specification value;
• may be defective.
1
Defects arise from two sources:
• deterministic engineering-tolerance violations;
• random process defects.
Your program must simulate the production run, classify items, compute summary statistics,
and write a report.
4. Student-Specific Profile
You will be provided with the following function in instructor-supplied code:
void generate_profile(const char *student_id, StudentProfile *profile);
The generated profile has the form:
typedef struct {
unsigned int seed; /* must be used with rng\_seed() */
double defect_prob;
double tolerance;
double min_spec;
double max_spec;
double type_ratio;
} StudentProfile;
You must:
• call generate_profile() in main();
• use all generated parameters in your simulation.
5. Seeding the Random Number Generator (Mandatory)
The random number generator must be initialised using the seed stored in the generated student
profile.
rng_seed(profile.seed);
This must be done exactly once before any random numbers are generated.
Important:
• Failure to use the provided seed will produce non-reproducible results.
• You must not call rng_seed() anywhere else in your program.
• Programs that do not use the correct seed will lose marks under correctness.
2
6. Product Types
You must simulate two product types:
• ROD
• SHEET
Define:
typedef enum {
ROD = 0,
SHEET = 1
} ProductType;
7. Data Structures
Define:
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
8. Simulation Model
For each item, your program must do the following:
1. Select a product type using type_ratio.
2. Generate a specification value:
x ∼ U (a, b)
where a = profile.min_spec and b = profile.max_spec.
3. Apply the dimensional-defect rule:
|x − round(x)| > δ
where δ = profile.tolerance.
4. Apply a random process defect:
X ∼ Bernoulli(p)
where p = profile.defect_prob.
You may use functions such as round() and fabs() from <math.h>.
An item is defective if either the dimensional criterion or the random-defect criterion is true.
If both conditions occur, the defect type must be BOTH_DEFECTS.
3
9. Random Number Generation Constraint (Important)
To ensure reproducibility across all submissions, your program must follow a fixed sequence of
random number usage.
For each item, random values must be consumed in the following order:
1. product type selection;
2. specification generation;
3. random defect generation.
Rules:
• Exactly three calls to rng_uniform01() must be made per item.
• The random defect must always be generated, even if the item has already been identified
as defective by the dimensional rule.
• You must not skip, reorder, or add extra random-number calls inside the per-item simula-
tion logic.
You will be provided with rng.h and rng.c. These must be used for all random number
generation. You may assume a uniform random number can be generated using:
double rng_uniform01();
Warning: Incorrect RNG ordering will change the entire random sequence and therefore pro-
duce incorrect results. Each of the three random values must be generated unconditionally for
every item, regardless of intermediate results.
10. Required Functions
You must implement at least the following functions:
Item generate_item(int id, const StudentProfile *profile);
int check_defect(Item *item, const StudentProfile *profile);
double compute_mean(const double arr[], int n);
double compute_stddev(const double arr[], int n, double mean);
generate_item() must initialise the item (id, type, spec) but must not assign the defect
field.
check_defect() must determine and update the defect field.
11. Simulation Process
Your program must implement the following overall sequence:
1. Parse the command-line arguments to obtain:
• student ID;
• number of items N (N must be between 20 and 300).
4
• output filename.
2. Call generate_profile() to construct a StudentProfile from the student ID.
3. Initialise the random number generator exactly once using:
rng_seed(profile.seed);
4. For each item i = 1, 2, . . . , N :
• call generate_item() and store the returned Item;
• call check_defect() to update the item;
• store the specification value for later statistical computation.
5. You may print a human-readable summary to standard output for debugging purposes.
This output is not assessed.
6. Compute mean, standard deviation, and defect counts before writing the report. Mean
and standard deviation are to be computed over the specification values of all simulated
items.
7. Write a report to the output file.
If your results differ from expectations, check that your random number generation order
exactly follows the specification.
12. Output Report Format (Strict Requirement)
Your program must write a report to the output file specified on the command line.
The report format is strictly defined. You must follow:
• exact field names,
• exact ordering of lines,
• exact numeric formatting.
Failure to follow this format will result in loss of marks under correctness. All
reported numerical values must be computed using double precision.
Format Specification
The report must contain the following lines, in the exact order shown:
STUDENT_ID: <student_id>
NUM_ITEMS: <N>
SEED: <seed>
DEFECT_PROB: <p>
TOLERANCE: <delta>
MIN_SPEC: <a>
MAX_SPEC: <b>
TYPE_RATIO: <r>
TOTAL_DEFECTS: <total_defects>
DEFECT_RATE: <defect_rate>
5
MEAN_SPEC: <mean>
STDDEV_SPEC: <stddev>
COUNT_ROD: <count_rod>
COUNT_SHEET: <count_sheet>
DEFECT_ROD: <defect_rod>
DEFECT_SHEET: <defect_sheet>
Formatting Rules
• All floating-point values must be printed using %.4f.
• Integer values must be printed as standard decimal integers.
• There must be exactly one space after the colon in each line.
• No additional text, comments, or blank lines are permitted beyond what is shown above.
Your report will be compared against a reference format. Even small deviations in
formatting may result in loss of marks.
Example (Illustrative Only)
STUDENT_ID: 1234567
NUM_ITEMS: 100
SEED: 3819201
DEFECT_PROB: 0.0800
TOLERANCE: 0.0700
MIN_SPEC: 5.0000
MAX_SPEC: 20.0000
TYPE_RATIO: 0.6000
TOTAL_DEFECTS: 18
DEFECT_RATE: 0.1800
MEAN_SPEC: 12.4376
STDDEV_SPEC: 4.1882
COUNT_ROD: 61
COUNT_SHEET: 39
DEFECT_ROD: 10
DEFECT_SHEET: 8
Note: The numerical values above are examples only and will differ for each student.
13. Command-Line Interface
You will be provided with CLI parsing code. Your program will be executed in the form:
./steelsim -id 1234567 -n 100 -o report.txt
Arguments:
• -id: student ID;
• -n: number of items to simulate;
6
• -o: output filename.
If -n or -o are not provided, default values will be used as implemented in the provided CLI
module.
14. Provided Files
You will be provided with the following source files:
• cli.h, cli.c
– Command-line parsing functionality.
– Do not modify these files.
• profile.h, profile.c
– Generates a student-specific simulation profile.
– Do not modify these files.
• rng.h, rng.c
– Custom deterministic random number generator.
– Must be used for all random-number generation.
– Do not modify these files.
You are required to implement the following files:
• main.c
• simulate.c, simulate.h
• stats.c, stats.h
• report.c, report.h
You may create additional .c / .h files if needed, but your Makefile must compile them.
However, you must not modify any instructor-provided files.
Important: Any modification to instructor-provided files may result in significant loss of
marks.
15. Compilation
You must compile and link your code with the instructor-supplied modules.
Example:
gcc -Wall -Wextra -std=c11 main.c simulate.c stats.c profile.c cli.c rng.c \
-o steelsim -lm
Note: The math library must be linked using -lm.
7
16. Assessment Structure and Marking
The assignment has two assessed components:
• a base technical mark out of 100, awarded for the implementation itself;
• a reflection mark out of 10, awarded separately.
The reflection mark does not add extra marks to the assignment. Instead, it is used to
modulate the final assignment mark in a transparent and bounded way. The base technical
mark is first determined out of 100. The reflection mark is then used once to adjust this mark.
No additional scaling is applied.
16.1 Base Technical Mark (out of 100)
Component Description Marks
Correctness Accurate simulation results, including correct RNG usage, profile
usage, defect logic, and report formatting
40
Program Design Modular structure, appropriate decomposition, and sensible in-
terfaces
20
Pointers & Memory Correct use of value semantics, pointers, arrays, and no unneces-
sary globals
15
Statistics Correct computation of mean and sample standard deviation 15
Build Process Successful compilation and linking with the provided modules 10
16.2 Reflection Mark (out of 10)
The reflection is marked separately out of 10. It is used to assess your understanding of your
own design choices and results.
16.3 Final Mark Calculation
Let:
• Ma be your base technical mark out of 100;
• Mr be your reflection mark out of 10.
Your final assignment mark is calculated as:
Mfinal = Ma × (0.8 + 0.02Mr)
This means:
• the base technical mark remains the main determinant of performance;
• the reflection mark adjusts the final mark based on demonstrated understanding;
• there is only one final scaling step, applied after the technical work has been marked.
8
17. Reflection (300–500 words)
Submit a short reflection addressing the following:
• Why does generate_item() return a struct instead of taking an Item *?
• Why does check_defect() take a pointer?
• Why must array size be passed explicitly into functions such as compute_mean()?
• How did your generated profile influence the behaviour of your simulation results?
Your reflection must explicitly reference your generated profile values and observed output.
18. AI Usage Policy
AI tools may be used as reference material. However:
• all submitted code must be understood by you;
• your submission must remain your own work;
• you must be able to explain your implementation in writing if required.
Code that compiles but is inconsistent with the specification, especially with respect to
random-number usage, function design, or profile usage, will lose marks.
19. Submission
Submit:
• all required student-implemented .c and .h source files;
• a Makefile;
• the generated output report file;
• the reflection document.
Note: Submit only the source files that you have implemented. Do not submit or modify
instructor-provided files (cli.*, profile.*, rng.*). Your program will be compiled using
the original instructor-provided versions of these files. Submissions that depend on modified
instructor-provided files may not compile and will lose marks under correctness.
9