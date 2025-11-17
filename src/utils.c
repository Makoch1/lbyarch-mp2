#include "utils.h"
#include <stdio.h>

void correctness_check(double *asm_output, double *c_output, int n)
{
    for (int i = 0; i < n; i++) {
        if (asm_output[i] != c_output[i]) {
            printf("The x86-64 kernel output is incorrect!\n");

            return;
        }
    }

    printf("The x86-64 kernel output is correct.\n");
}

double *initialize_vector(int n, double init_value)
{
    double *vector = (double *)malloc(n * sizeof(double));

    if (vector == NULL) {
        printf("ERR: malloc call failed");
        exit(1);
    }

    for (int i = 0; i < n; i++) {
        vector[i] = init_value;
    }

    return vector;
}

void print_avg_exec_times(double *asm_times, double *c_times, int vector_size, int n)
{
    int vector_size_exp = (int)log2((double)vector_size);

    // if n is one (one trial), no need to calc average
    if (n == 1) {
        printf("\nFor size [2^%d], execution times are:\n", vector_size_exp);
        printf("ASM: %.*f s\n", DBL_DIG, asm_times[0]);
        printf("C: %.*f s\n", DBL_DIG, c_times[0]);

        return;
    }

    double total_asm_time = 0;
    double total_c_time = 0;

    for (int j = 0; j < n; j++) {
        total_asm_time += asm_times[j];
        total_c_time += c_times[j];
    }

    printf("\nFor size [2^%d], average execution times are:\n", vector_size_exp);
    printf("ASM: %.*f s\n", DBL_DIG, total_asm_time / n);
    printf("C: %.*f s\n", DBL_DIG, total_c_time / n);
}

void print_outputs(double *asm_output, double *c_output, int n)
{
    n = n <= 10 ? n : 10; // limit to printing 10 elements only

    printf("ASM output vector -> \t");
    for (int i = 0; i < n; i++) {
        printf("%lf, ", asm_output[i]);
    }

    printf("\n");

    printf("C output vector -> \t");
    for (int i = 0; i < n; i++) {
        printf("%lf, ", c_output[i]);
    }

    printf("\n");
}

