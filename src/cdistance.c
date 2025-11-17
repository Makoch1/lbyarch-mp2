#include "cdistance.h"

void cdistance(int n, double *x1, double *x2, double *y1, double *y2, double *z)
{
    for (int i = 0; i < n; i++) {
        double left = x2[i] - x1[i];
        left = left * left;

        double right = y2[i] - y1[i];
        right = right * right;

        z[i] = sqrt(left + right);
    }
}
