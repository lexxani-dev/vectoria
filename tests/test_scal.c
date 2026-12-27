#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "vectoria_level1.h"

static int eq(double a, double b) { return fabs(a - b) < 1e-12; }

int main(void)
{
    { // vct_scal base case (alpha>0, inc=1)
        double x[3] = {1, 2, 3};
        double x_expected[3] = {2, 4, 6};

        vct_scal(3, 2.0, x, 1);

        for (int i = 0; i < 3; i++)
            assert(eq(x[i], x_expected[i]));
    }
    { // vct_scal alpha=1, alpha=0, alpha<0
        double x[3] = {1, -2, 3};
        double x_one[3] = {1, -2, 3};
        vct_scal(3, 1.0, x, 1);
        for (int i = 0; i < 3; i++)
            assert(eq(x[i], x_one[i]));

        double x_neg[3] = {-2, 4, -6};
        vct_scal(3, -2.0, x, 1);
        for (int i = 0; i < 3; i++)
            assert(eq(x[i], x_neg[i]));

        vct_scal(3, 0.0, x, 1);
        for (int i = 0; i < 3; i++)
            assert(eq(x[i], 0.0));
    }
    { // vct_scal inc!=1 (stride) and inc<0
        double x[5] = {1, 100, 2, 100, 3};
        double x_expected[5] = {3, 100, 6, 100, 9};

        vct_scal(3, 3.0, x, 2);

        for (int i = 0; i < 5; i++)
            assert(eq(x[i], x_expected[i]));

        double y[3] = {1, 2, 3};
        double y_expected[3] = {-1, -2, -3};

        vct_scal(3, -1.0, &y[2], -1);

        for (int i = 0; i < 3; i++)
            assert(eq(y[i], y_expected[i]));
    }
    { // vct_scal invalid inputs (n<=0, inc=0, NULL)
        double x[3] = {1, 2, 3};
        double x_before[3] = {1, 2, 3};

        vct_scal(0, 2.0, x, 1);
        vct_scal(-2, 2.0, x, 1);
        vct_scal(3, 2.0, x, 0);
        vct_scal(3, 2.0, NULL, 1);

        for (int i = 0; i < 3; i++)
            assert(eq(x[i], x_before[i]));
    }
    { // vct_scal_copy base case (inc=1, source unchanged)
        double x[3] = {1, 2, 3};
        double y[3] = {10, 20, 30};
        double y_expected[3] = {2, 4, 6};

        vct_scal_copy(3, 2.0, x, 1, y, 1);

        for (int i = 0; i < 3; i++)
        {
            assert(eq(y[i], y_expected[i]));
            assert(eq(x[i], i + 1));
        }
    }
    { // vct_scal_copy alpha=1, alpha=0, alpha<0
        double x[3] = {1, -2, 3};
        double y[3] = {0, 0, 0};

        vct_scal_copy(3, 1.0, x, 1, y, 1);
        for (int i = 0; i < 3; i++)
            assert(eq(y[i], x[i]));

        vct_scal_copy(3, -2.0, x, 1, y, 1);
        double y_neg[3] = {-2, 4, -6};
        for (int i = 0; i < 3; i++)
            assert(eq(y[i], y_neg[i]));

        vct_scal_copy(3, 0.0, x, 1, y, 1);
        for (int i = 0; i < 3; i++)
            assert(eq(y[i], 0.0));
    }
    { // vct_scal_copy strides (incx=2, incy=2) and negative strides
        double x[5] = {1, 99, 2, 99, 3};
        double y[5] = {10, 88, 20, 88, 30};
        double y_expected[5] = {3, 88, 6, 88, 9};

        vct_scal_copy(3, 3.0, x, 2, y, 2);

        for (int i = 0; i < 5; i++)
            assert(eq(y[i], y_expected[i]));

        double a[3] = {1, 2, 3};
        double b[3] = {0, 0, 0};
        double b_expected[3] = {6, 4, 2};

        vct_scal_copy(3, 2.0, &a[2], -1, b, 1);
        for (int i = 0; i < 3; i++)
            assert(eq(b[i], b_expected[i]));

        double c[3] = {0, 0, 0};
        vct_scal_copy(3, 2.0, a, 1, &c[2], -1);
        for (int i = 0; i < 3; i++)
            assert(eq(c[i], b_expected[i]));
    }
    { // vct_scal_copy invalid inputs (n<=0, inc=0, NULL)
        double x[3] = {1, 2, 3};
        double y[3] = {10, 20, 30};
        double y_before[3] = {10, 20, 30};

        vct_scal_copy(0, 2.0, x, 1, y, 1);
        vct_scal_copy(-2, 2.0, x, 1, y, 1);
        vct_scal_copy(3, 2.0, x, 0, y, 1);
        vct_scal_copy(3, 2.0, x, 1, y, 0);
        vct_scal_copy(3, 2.0, NULL, 1, y, 1);
        vct_scal_copy(3, 2.0, x, 1, NULL, 1);
        vct_scal_copy(3, 2.0, NULL, 1, NULL, 1);

        for (int i = 0; i < 3; i++)
            assert(eq(y[i], y_before[i]));
    }
    printf("Ok\n");
    return 0;
}
