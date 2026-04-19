#include "print.h"
#include <stdio.h>
#include <string.h>

void print_int(int x) {
    printf("int: %d\n", x);
}

void print_uint(unsigned int x) {
    printf("uint: %u\n", x);
}

void print_double(double x) {
    printf("double: %.6f\n", x);
}

void print_char(char x) {
    printf("char: '%c' (ASCII %d)\n", x, (int)x);
}

void print_string(const char *x) {
    printf("string: \"%s\" (len=%zu)\n", x, strlen(x));
}

void print_item(const Item *item) {
    printf("Item{id=%d type=%s spec=%.4f defect=%s}",
           item->id,
           item->type == 0 ? "ROD" : "SHEET",
           item->spec,
           item->defect == 0 ? "NO_DEFECT" :
           (item->defect == 1 ? "DIMENSIONAL" :
            (item->defect == 2 ? "RANDOM" : "BOTH")));
}

void print_profile(const StudentProfile *prof) {
    printf("Profile{seed=%u p=%.4f tol=%.4f min=%.4f max=%.4f ratio=%.4f}",
           prof->seed, prof->defect_prob, prof->tolerance,
           prof->min_spec, prof->max_spec, prof->type_ratio);
}

void print_ptr(void *x) {
    printf("ptr: %p\n", x);
}

// Auto-dereference pointer functions - prints value AND address
void print_int_ptr(int *x) {
    printf("int* ptr=%p val=", (void*)x);
    if (x) printf("%d\n", *x);
    else printf("(null)\n");
}

void print_uint_ptr(unsigned int *x) {
    printf("uint* ptr=%p val=", (void*)x);
    if (x) printf("%u\n", *x);
    else printf("(null)\n");
}

void print_double_ptr(double *x) {
    printf("double* ptr=%p val=", (void*)x);
    if (x) printf("%.6f\n", *x);
    else printf("(null)\n");
}

void print_char_ptr(char *x) {
    printf("char* ptr=%p val=", (void*)x);
    if (x) printf("\"%s\"\n", x);
    else printf("(null)\n");
}

void print_item_ptr(Item *x) {
    printf("Item* ptr=%p val=", (void*)x);
    if (x) {
        printf("{id=%d type=%s spec=%.4f defect=%s}\n",
               x->id,
               x->type == 0 ? "ROD" : "SHEET",
               x->spec,
               x->defect == 0 ? "NO_DEFECT" :
               (x->defect == 1 ? "DIMENSIONAL" :
                (x->defect == 2 ? "RANDOM" : "BOTH")));
    } else {
        printf("(null)\n");
    }
}

void print_profile_ptr(StudentProfile *x) {
    printf("StudentProfile* ptr=%p val=", (void*)x);
    if (x) {
        printf("{seed=%u p=%.4f tol=%.4f min=%.4f max=%.4f ratio=%.4f}\n",
               x->seed, x->defect_prob, x->tolerance,
               x->min_spec, x->max_spec, x->type_ratio);
    } else {
        printf("(null)\n");
    }
}