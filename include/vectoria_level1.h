/* vectoria_level1.h – Public API for Vectoria BLAS-like level 1 functions */
#ifndef VECTORIA_LEVEL1_H
#define VECTORIA_LEVEL1_H

#ifdef __cplusplus
extern "C"
{
#endif

    /**
     * General conventions for Vectoria Level 1
     * 
     * Vector length:
     *  - n specifies the number of elements to be processed.
     *  - If n <= 0, no vector elements are accessed or modified.
     *      -> Functions returning double return 0.0.
     *      -> Functions returning void return immediately.
     *      -> Functions returning indexes return -1.
     * 
     * Increments:
     *  - Increments (incx, incy, incz) specify the stride between 
     *    consecutive logical elements of a vector.
     *  - Operations are applied in logical traversal  order.
     *  - Positive increments traverse the vector forwards.
     *  - Negative increments traverse the vector backwards.
     *  - Zero increments repeatedly access the same element. 
     *    This applies to both read and write operations.
     * 
     * Memory requirements:
     *  - Each vector pointer must refer to the first element used
     *    by the operation, regardless of the increments sign.
     *  - For n > 0, the required memory span of each vector is
     *    at least 1 + (n-1)*|inc| elements.
     *  - All accessed elements must lie within the same underlying 
     *    array for each respective vector.
     * 
     * Indexing:
     *  - All returned indices are zero-based and refer to the
     *    logical traversal order of the vector.
     *  - The caller is responsible for ensuring that all memory
     *     requirements are satisfied.
     */

       /*
     * Computes the dot product of two double-precision vectors.
     *
     * Parameters:
     *   n     – number of elements
     *   x     – pointer to first vector
     *   incx  – stride for x
     *   y     – pointer to second vector
     *   incy  – stride for y
     *
     * Operation:
     *   result ← Σ x[i*incx] * y[i*incy] for i = 0...n-1
     *
     * Returns:
     *   The sum of x[i*incx] * y[i*incy] for i = 0...n-1.
     *
     * Notes:
     *   - Function does not modify input vectors.
     */
    double vct_dot(int n, const double *x, int incx, const double *y, int incy);

    /*
     * Scales a vector x by the scalar alpha (in-place).
     *
     * Parameters:
     *   n      – number of elements
     *   alpha  – scalar multiplier
     *   x      – pointer to vector to be scaled (in-place)
     *   incx   – stride for x
     *
     * Operation:
     *   x[i*incx] ← alpha * x[i*incx] for i = 0...n-1
     */
    void vct_scal(int n, double alpha, double *x, int incx);

    /*
     * Scales a source vector x by the scalar alpha and stores the result in y (out-of-place).
     *
     * Parameters:
     *   n      – number of elements
     *   alpha  – scalar multiplier
     *   x      – pointer to source vector (input)
     *   incx   – stride for x
     *   y      – pointer to destination vector (output)
     *   incy   – stride for y
     *
     * Operation:
     *   y[i*incy] ← alpha * x[i*incx] for i = 0...n-1
     *
     * Notes:
     *   - x and y must not overlap.
     */
    void vct_scal_copy(int n, double alpha, const double *x, int incx, double *y, int incy);

    /*
     * Adds (or subtracts) a scaled vector x to/from vector y (in-place).
     *
     * Parameters:
     *   n      – number of elements
     *   alpha  – scalar multiplier (use negative for subtraction)
     *   x      – pointer to input vector to be scaled
     *   incx   – stride for x
     *   y      – pointer to input/output vector to which the result is added
     *   incy   – stride for y
     *
     * Operation:
     *   y[i*incy] ← alpha * x[i*incx] + y[i*incy] for i = 0...n-1
     */
    void vct_axpy(int n, double alpha, const double *x, int incx, double *y, int incy);

    /*
     * Adds (or subtracts) a scaled vector x to/from vector y and stores the result in vector z (out-of-place).
     *
     * Parameters:
     *   n      – number of elements
     *   alpha  – scalar multiplier (use negative for subtraction)
     *   x      – pointer to input vector to be scaled
     *   incx   – stride for x
     *   y      – pointer to input vector to which the result is added
     *   incy   – stride for y
     *   z      – pointer to output vector in which the result is stored
     *   incz   – stride for z
     *
     * Operation:
     *   z[i*incz] ← alpha * x[i*incx] + y[i*incy] for i = 0...n-1
     *
     * Notes:
     *   - x, y, and z must not overlap in a way that affects the result.
     */
    void vct_axpy_copy(int n, double alpha, const double *x, int incx, const double *y, int incy, double *z, int incz);

    /*
     * Copies a vector x into a vector y.
     *
     * Parameters:
     *   n     – number of elements
     *   x     – pointer to input vector to be copied
     *   incx  – stride for x
     *   y     – pointer to output vector in which the copy of x is stored
     *   incy  – stride for y
     *
     * Operation:
     *   y[i*incy] ← x[i*incx] for i = 0...n-1
     *
     * Notes:
     *   - x and y must not overlap.
     */
    void vct_copy(int n, const double *x, int incx, double *y, int incy);

    /*
     * Swaps the contents of two double-precision vectors element-wise (in-place).
     *
     * Parameters:
     *   n     – number of elements
     *   x     – pointer to first vector
     *   incx  – stride for x
     *   y     – pointer to second vector
     *   incy  – stride for y
     *
     * Operation:
     *   x[i*incx] ↔ y[i*incy] for i = 0...n-1
     *
     * Notes:
     *   - Swapping is done in-place without allocating extra memory.
     */
    void vct_swap(int n, double *x, int incx, double *y, int incy);

    /*
     * Computes the Euclidean (ℓ₂) norm of a double-precision vector.
     *
     * Parameters:
     *   n     – number of elements
     *   x     – pointer to input vector
     *   incx  – stride for x
     *
     * Operation:
     *   ‖x‖₂ = sqrt( Σ x[i*incx]² ) for i = 0...n-1
     *
     * Returns:
     *   The Euclidean norm of x.
     *
     * Notes:
     *   - Function does not modify the input vector.
     */
    double vct_nrm2(int n, const double *x, int incx);

    /*
     * Computes the Manhattan (ℓ₁) norm of a double-precision vector.
     *
     * Parameters:
     *   n     – number of elements
     *   x     – pointer to input vector
     *   incx  – stride for x
     *
     * Operation:
     *   ‖x‖₁ = Σ |x[i*incx]| for i = 0...n-1
     *
     * Returns:
     *   The Manhattan norm (absolute sum) of x.
     *
     * Notes:
     *   - Function does not modify the input vector.
     */
    double vct_absum(int n, const double *x, int incx);

    /*
     * Finds the index of the first element with the largest absolute value in a double-precision vector.
     *
     * Parameters:
     *   n     – number of elements
     *   x     – pointer to input vector
     *   incx  – stride for x
     *
     * Operation:
     *   index ← argmax(i = 0...n-1) |x[i*incx]|
     *
     * Returns:
     *   The index of the first element with the largest absolute value.
     *
     * Notes:
     *   - Function does not modify the input vector.
     */
    int vct_iamax(int n, const double *x, int incx);

#ifdef __cplusplus
}
#endif

#endif /* VECTORIA_LEVEL1_H */