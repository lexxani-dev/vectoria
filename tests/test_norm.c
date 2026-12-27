#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "vectoria_level1.h"

static int eq(double a, double b) { return fabs(a - b) < 1e-12; }

int main(void)
{
    { // Base case (inc=1)
        double x[2] = {3, 4};
        assert(eq(vct_nrm2(2, x, 1), 5.0));

        double y[5] = {1, 2, 3, 4, 5};
        assert(eq(vct_nrm2(5, y, 1), sqrt(55.0)));
    }
    { // Negative values and zeros
        double x[2] = {-3, 4};
        assert(eq(vct_nrm2(2, x, 1), 5.0));

        double z[3] = {0, 0, 0};
        assert(eq(vct_nrm2(3, z, 1), 0.0));
    }
    { // n<=0
        double x[3] = {1, 2, 3};
        assert(eq(vct_nrm2(0, x, 1), 0.0));
        assert(eq(vct_nrm2(-2, x, 1), 0.0));
    }
    { // inc!=1 (stride)
        double x[5] = {3, 99, 4, 99, 0};
        assert(eq(vct_nrm2(3, x, 2), 5.0));
    }
    { // inc<0
        double x[3] = {3, 0, 4};
        assert(eq(vct_nrm2(3, &x[2], -1), 5.0));
    }
    { // inc=0
        double x[3] = {3, 4, 5};
        assert(eq(vct_nrm2(3, x, 0), 0.0));
    }
    { // NULL pointer
        assert(eq(vct_nrm2(3, NULL, 1), 0.0));
    }
    printf("Ok\n");
    return 0;
}
