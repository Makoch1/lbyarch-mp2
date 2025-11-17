#include <stdio.h>
#include <stdlib.h>
#include <float.h>
#include <math.h>

void correctness_check(double *asm_output, double *c_output, int n);
double *initialize_vector(int n, double init_value);
void print_avg_exec_times(double *asm_times, double *c_times, int vector_size, int n);
void print_outputs(double *asm_output, double *c_output, int n);
