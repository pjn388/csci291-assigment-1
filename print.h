// print.h — With auto-dereference for pointers
#ifndef PRINT_H
#define PRINT_H
#include <stdio.h>
#include <string.h>
#include "profile.h"

typedef struct {
    int id;
    int type;
    double spec;
    int defect;
} Item;

void print_int(int x);
void print_uint(unsigned int x);
void print_double(double x);
void print_char(char x);
void print_string(const char *x);
void print_item(const Item *item);
void print_profile(const StudentProfile *prof);
void print_ptr(void *x);

// Auto-deref wrappers for pointer types
void print_int_ptr(int *x);
void print_uint_ptr(unsigned int *x);
void print_double_ptr(double *x);
void print_item_ptr(Item *x);
void print_profile_ptr(StudentProfile *x);

// Generic dispatcher - uses _Generic to select right function
// For pointers: auto-dereferences before printing value + address
// For non-pointers: prints value directly
#define print(expr) _Generic((expr),             \
    int: print_int,                              \
    unsigned int: print_uint,                    \
    char: print_char,                            \
    double: print_double,                        \
    const char *: print_string,                  \
    Item: print_item,                            \
    StudentProfile: print_profile,               \
    int *: print_int_ptr,                        \
    unsigned int *: print_uint_ptr,              \
    double *: print_double_ptr,                  \
    Item *: print_item_ptr,                      \
    StudentProfile *: print_profile_ptr,         \
    default: print_ptr                          \
)(expr)

#endif