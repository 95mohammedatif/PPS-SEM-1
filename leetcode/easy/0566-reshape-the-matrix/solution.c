/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** matrixReshape(int** mat, int matSize, int* matColSize, int r, int c, int* returnSize, int** returnColumnSizes) {
    int m = matSize;
    int n = matColSize[0];

    if (m * n != r * c) {
        *returnSize = m;
        *returnColumnSizes = (int*)malloc(m * sizeof(int));
        int** original = (int**)malloc(m * sizeof(int*));
        for (int i = 0; i < m; i++) {
            (*returnColumnSizes)[i] = n;
            original[i] = (int*)malloc(n * sizeof(int));
            for (int j = 0; j < n; j++) {
                original[i][j] = mat[i][j];
            }
        }
        return original;
    }

    *returnSize = r;
    *returnColumnSizes = (int*)malloc(r * sizeof(int));
    int** reshaped = (int**)malloc(r * sizeof(int*));
    for (int i = 0; i < r; i++) {
        (*returnColumnSizes)[i] = c;
        reshaped[i] = (int*)malloc(c * sizeof(int));
    }

    int total = m * n;
    for (int idx = 0; idx < total; idx++) {
        int srcRow = idx / n;
        int srcCol = idx % n;
        int dstRow = idx / c;
        int dstCol = idx % c;
        reshaped[dstRow][dstCol] = mat[srcRow][srcCol];
    }

    return reshaped;
}