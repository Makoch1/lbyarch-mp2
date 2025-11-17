#include <stdlib.h>
#include <time.h>
#include "cdistance.h"
#include "utils.h"

extern void asmdistance(int n, double *x1, double *x2, double *y1, double *y2, double *z);

int main(int argc, char *argv[])
{
    if (argc != 1 && argc != 2) {
        printf("Usage: ./main <number_of_trials> or ./main\n");

        return 1;
    }

    int sizes[3] = {
        1048576, // 2^20
        16777216, // 2^24
        134217728 // 2^27
    };

    for (int i = 0; i < 3; i++) {
        int n = sizes[i];

        double *x1 = initialize_vector(n, 1.0);
        double *x2 = initialize_vector(n, 2.0);
        double *y1 = initialize_vector(n, 1.0);
        double *y2 = initialize_vector(n, 2.0);
        double *asm_output = initialize_vector(n, 0.0);
        double *c_output = initialize_vector(n, 0.0);

        int n_trials = argc == 1 ? 1 : atoi(argv[1]);

        // stores the time results of trials
        double *asm_times = initialize_vector(n_trials, 0.0);
        double *c_times = initialize_vector(n_trials, 0.0);

        for (int j = 0; j < n_trials; j++) {
            clock_t begin;
            clock_t end;

            begin = clock();
            asmdistance(n, x1, x2, y1, y2, asm_output);
            end = clock();

            asm_times[j] = (double)(end - begin) / CLOCKS_PER_SEC;

            begin = clock();
            cdistance(n, x1, x2, y1, y2, c_output);
            end = clock();

            c_times[j] = (double)(end - begin) / CLOCKS_PER_SEC;
        }

        print_avg_exec_times(asm_times, c_times, sizes[i], n_trials);
        printf("\n");
        print_outputs(asm_output, c_output, n);
        correctness_check(asm_output, c_output, n);

        free(asm_times);
        free(c_times);

        free(x1);
        free(x2);
        free(y1);
        free(y2);
        free(asm_output);
        free(c_output);
    }
}

