#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "vectoria_level1.h"

static int eq(double a, double b) { return fabs(a - b) < 1e-12; }

int main(void)
{
    { // Base case (alpha>0, inc=1)
        double x[5] = {1, 2, 3};
        double y[3] = {10, 20, 30};
        double alpha = 2.0;
        double y_expected[3] = {12, 24, 36};

        vct_axpy(3, alpha, x, 1, y, 1);

        const double *pe = y_expected;
        double *py = y;
        for (int i = 0; i < 3; i++, pe++, py++)
            assert(eq(*py, *pe));
    }
    { // n<=0 (-> y must remain unchanged as n<=0 is invalid)
        double x[3] = {1, 2, 3};
        double y[3] = {10, 20, 30};
        double y_before[3] = {10, 20, 30};
        double alpha = 2;

        vct_axpy(0, alpha, x, 1, y, 1);

        const double *pb = y_before;
        double *py = y;
        for (int i = 0; i < 3; i++, pb++, py++) // inc=1 here
            assert(eq(*pb, *py));
    }
    { // inc=0 (-> y must remain unchanged as inc=0 is invalide stride)
        double x[3] = {1, 2, 3};
        double y[3] = {10, 20, 30};
        double y_before[3] = {10, 20, 30};
        double alpha = 2;

        vct_axpy(3, alpha, x, 0, y, 1);

        const double *pb = y_before;
        double *py = y;
        for (int i = 0; i < 3; i++, pb++, py++) // inc=1 here
            assert(eq(*pb, *py));
    }
    { // inc=0 (-> y must remain unchanged as inc=0 is invalide stride)
        double x[3] = {1, 2, 3};
        double y[3] = {10, 20, 30};
        double y_before[3] = {10, 20, 30};
        double alpha = 2;

        vct_axpy(3, alpha, x, 1, y, 0);

        const double *pb = y_before;
        double *py = y;
        for (int i = 0; i < 3; i++, pb++, py++) // inc=1 here
            assert(eq(*pb, *py));
    }
    { // inc != 1 (stride)
        double x[5] = {1, 2, 3, 4, 5};
        double y[3] = {10, 20, 30};
        double alpha = 2.0;
        double y_expected[3] = {12, 26, 40}; // y + 2*x_strided

        vct_axpy(3, alpha, x, 2, y, 1);

        const double *pe = y_expected;
        double *py = y;
        for (int i = 0; i < 3; i++, pe++, py++)
            assert(eq(*py, *pe));
    }
    { // inc != 1 (stride)
        double x[3] = {1, 2, 3};
        double y[5] = {10, 100, 20, 100, 30};
        double alpha = 2.0;
        double y_expected[5] = {12, 100, 24, 100, 36}; // y_strided + 2*x

        vct_axpy(3, alpha, x, 1, y, 2);

        const double *pe = y_expected;
        double *py = y;
        for (int i = 0; i < 5; i++, pe++, py++)
            assert(eq(*py, *pe));
    }
    { // inc<0
        double x[3] = {1, 2, 3};
        double y[3] = {10, 20, 30};
        double alpha = 2.0;
        double y_expected[3] = {16, 24, 32};

        vct_axpy(3, alpha, &x[2], -1, y, 1);

        const double *pe = y_expected;
        double *py = y;

        for (int i = 0; i < 3; i++, pe++, py++)
        {
            assert(eq(*py, *pe));
        }
    }
    { // inc<0 (incy=-1: y[2]+=2*x[0], y[1]+=2*x[1], y[0]+=2*x[2])
        double x[3] = {1, 2, 3};
        double y[3] = {10, 20, 30};
        double alpha = 2.0;
        double y_expected[3] = {16, 24, 32};

        vct_axpy(3, alpha, x, 1, &y[2], -1);

        const double *pe = y_expected;
        double *py = y;

        for (int i = 0; i < 3; i++, pe++, py++)
        {
            assert(eq(*py, *pe));
        }
    }
    { // alpha=0
        double x[3] = {1, 2, 3};
        double y[3] = {10, 20, 30};
        double alpha = 0.0;
        double y_expected[3] = {10, 20, 30};

        vct_axpy(3, alpha, x, 1, y, 1);

        const double *pe = y_expected;
        double *py = y;

        for (int i = 0; i < 3; i++, pe++, py++)
        {
            assert(eq(*py, *pe));
        }
    }
    { // alpha<0
        double x[3] = {1, 2, 3};
        double y[3] = {10, 20, 30};
        double alpha = -2.0;
        double y_expected[3] = {8, 16, 24};

        vct_axpy(3, alpha, x, 1, y, 1);

        const double *pe = y_expected;
        double *py = y;

        for (int i = 0; i < 3; i++, pe++, py++)
        {
            assert(eq(*py, *pe));
        }
    }
    { // vct_axpy invalid inputs (n<0, NULL pointers)
        double x[3] = {1, 2, 3};
        double y[3] = {10, 20, 30};
        double y_before[3] = {10, 20, 30};

        vct_axpy(-2, 2.0, x, 1, y, 1);
        for (int i = 0; i < 3; i++)
            assert(eq(y[i], y_before[i]));

        vct_axpy(3, 2.0, NULL, 1, y, 1);
        for (int i = 0; i < 3; i++)
            assert(eq(y[i], y_before[i]));

        vct_axpy(3, 2.0, x, 1, NULL, 1);
        vct_axpy(3, 2.0, NULL, 1, NULL, 1);
    }
    { // vct_axpy_copy base case (inc=1, inputs unchanged)
        double x[3] = {1, 2, 3};
        double y[3] = {10, 20, 30};
        double z[3] = {0, 0, 0};
        double z_expected[3] = {12, 24, 36};

        vct_axpy_copy(3, 2.0, x, 1, y, 1, z, 1);

        for (int i = 0; i < 3; i++)
        {
            assert(eq(z[i], z_expected[i]));
            assert(eq(x[i], i + 1));
            assert(eq(y[i], (i + 1) * 10));
        }
    }
    { // vct_axpy_copy strides (incx=2, incy=2, incz=2)
        double x[5] = {1, 99, 2, 99, 3};
        double y[5] = {10, 88, 20, 88, 30};
        double z[5] = {-1, -2, -3, -4, -5};
        double z_expected[5] = {12, -2, 24, -4, 36};

        vct_axpy_copy(3, 2.0, x, 2, y, 2, z, 2);

        for (int i = 0; i < 5; i++)
            assert(eq(z[i], z_expected[i]));
    }
    { // vct_axpy_copy negative strides and alpha<=0
        double x[3] = {1, 2, 3};
        double y[3] = {10, 20, 30};
        double z[3] = {0, 0, 0};
        // i=0: z[2]=2*x[2]+y[0]=16, i=1: z[1]=2*x[1]+y[1]=24, i=2: z[0]=2*x[0]+y[2]=32
        double z_expected[3] = {32, 24, 16};

        vct_axpy_copy(3, 2.0, &x[2], -1, y, 1, &z[2], -1);
        for (int i = 0; i < 3; i++)
            assert(eq(z[i], z_expected[i]));

        // incy<0: z[0]=2*x[0]+y[2]=32, z[1]=2*x[1]+y[1]=24, z[2]=2*x[2]+y[0]=16
        double z_incy[3] = {0, 0, 0};
        double z_incy_expected[3] = {32, 24, 16};
        vct_axpy_copy(3, 2.0, x, 1, &y[2], -1, z_incy, 1);
        for (int i = 0; i < 3; i++)
            assert(eq(z_incy[i], z_incy_expected[i]));

        double z_zero_alpha[3] = {10, 20, 30};
        vct_axpy_copy(3, 0.0, x, 1, y, 1, z, 1);
        for (int i = 0; i < 3; i++)
            assert(eq(z[i], z_zero_alpha[i]));

        double z_neg_alpha[3] = {8, 16, 24};
        vct_axpy_copy(3, -2.0, x, 1, y, 1, z, 1);
        for (int i = 0; i < 3; i++)
            assert(eq(z[i], z_neg_alpha[i]));
    }
    { // vct_axpy_copy invalid inputs (n<=0, inc=0, NULL pointers)
        double x[3] = {1, 2, 3};
        double y[3] = {10, 20, 30};
        double z[3] = {7, 8, 9};
        double z_before[3] = {7, 8, 9};

        vct_axpy_copy(0, 2.0, x, 1, y, 1, z, 1);
        vct_axpy_copy(-1, 2.0, x, 1, y, 1, z, 1);
        vct_axpy_copy(3, 2.0, x, 0, y, 1, z, 1);
        vct_axpy_copy(3, 2.0, x, 1, y, 0, z, 1);
        vct_axpy_copy(3, 2.0, x, 1, y, 1, z, 0);
        vct_axpy_copy(3, 2.0, NULL, 1, y, 1, z, 1);
        vct_axpy_copy(3, 2.0, x, 1, NULL, 1, z, 1);
        vct_axpy_copy(3, 2.0, x, 1, y, 1, NULL, 1);
        vct_axpy_copy(3, 2.0, NULL, 1, NULL, 1, NULL, 1);

        for (int i = 0; i < 3; i++)
            assert(eq(z[i], z_before[i]));
    }
    printf("Ok\n");
    return 0;
}