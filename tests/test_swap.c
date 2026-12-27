#include <stdio.h>
#include <assert.h>
#include <math.h>
#include "vectoria_level1.h"

static int eq(double a, double b) { return fabs(a - b) < 1e-12; }

int main(void)
{
    { // Base case (inc=1)
        double x[3] = {1, 2, 3};
        double y[3] = {10, 20, 30};
        double x_expected[3] = {10, 20, 30};
        double y_expected[3] = {1, 2, 3};

        vct_swap(3, x, 1, y, 1);

        for (int i = 0; i < 3; i++)
        {
            assert(eq(x[i], x_expected[i]));
            assert(eq(y[i], y_expected[i]));
        }
    }
    { // inc!=1 (stride, untouched elements preserved)
        double x[5] = {1, 100, 2, 100, 3};
        double y[3] = {10, 20, 30};
        double x_expected[5] = {10, 100, 20, 100, 30};
        double y_expected[3] = {1, 2, 3};

        vct_swap(3, x, 2, y, 1);

        for (int i = 0; i < 5; i++)
            assert(eq(x[i], x_expected[i]));
        for (int i = 0; i < 3; i++)
            assert(eq(y[i], y_expected[i]));
    }
    { // incy!=1 (stride, untouched elements preserved)
        double x[3] = {1, 2, 3};
        double y[5] = {10, 200, 20, 200, 30};
        double x_expected[3] = {10, 20, 30};
        double y_expected[5] = {1, 200, 2, 200, 3};

        vct_swap(3, x, 1, y, 2);

        for (int i = 0; i < 3; i++)
            assert(eq(x[i], x_expected[i]));
        for (int i = 0; i < 5; i++)
            assert(eq(y[i], y_expected[i]));
    }
    { // inc<0
        double x[3] = {1, 2, 3};
        double y[3] = {10, 20, 30};
        double x_expected[3] = {30, 20, 10};
        double y_expected[3] = {3, 2, 1};

        vct_swap(3, &x[2], -1, y, 1);

        for (int i = 0; i < 3; i++)
        {
            assert(eq(x[i], x_expected[i]));
            assert(eq(y[i], y_expected[i]));
        }

        double a[3] = {1, 2, 3};
        double b[3] = {10, 20, 30};
        double a_expected[3] = {10, 20, 30};
        double b_expected[3] = {1, 2, 3};

        vct_swap(3, &a[2], -1, &b[2], -1);

        for (int i = 0; i < 3; i++)
        {
            assert(eq(a[i], a_expected[i]));
            assert(eq(b[i], b_expected[i]));
        }
    }
    { // invalid inputs (n<=0, inc=0, NULL pointers)
        double x[3] = {1, 2, 3};
        double y[3] = {10, 20, 30};
        double x_before[3] = {1, 2, 3};
        double y_before[3] = {10, 20, 30};

        vct_swap(0, x, 1, y, 1);
        vct_swap(-2, x, 1, y, 1);
        vct_swap(3, x, 0, y, 1);
        vct_swap(3, x, 1, y, 0);
        vct_swap(3, NULL, 1, y, 1);
        vct_swap(3, x, 1, NULL, 1);
        vct_swap(3, NULL, 1, NULL, 1);

        for (int i = 0; i < 3; i++)
        {
            assert(eq(x[i], x_before[i]));
            assert(eq(y[i], y_before[i]));
        }
    }
    printf("Ok\n");
    return 0;
}
