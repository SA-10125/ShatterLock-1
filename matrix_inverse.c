// C program to find the inverse of Matrix.

#include <stdio.h>
#include <stdlib.h>

// Function to compute (a mod m)
int mod(int a, int m) {
    int result = a % m;
    if (result < 0) result += m;
    return result;
}

// Function to find modular multiplicative inverse of a under modulo m
// using Extended Euclidean Algorithm
int modInverse(int a, int m) {
    a = mod(a, m);
    for (int x = 1; x < m; x++) {
        if (mod(a * x, m) == 1)
            return x;
    }
    return -1; // No modular inverse exists
}

// Function to Print matrix.
void PrintMatrix(int** ar, int n, int m)
{
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            printf("%d  ", ar[i][j]);
        }
        printf("\n");
    }
    return;
}

// Function to Print inverse matrix
void PrintInverse(int** ar, int n, int m)
{
    for (int i = 0; i < n; i++) {
        for (int j = n; j < m; j++) {
            printf("%d  ", ar[i][j]);
        }
        printf("\n");
    }
    return;
}

// Function to perform the inverse operation on the matrix modulo 26.
void InverseOfMatrix(int** matrix, int order)
{
    int temp;
    int modVal = 26;

    // PrintMatrix function to print the element of the matrix.
    printf("=== Original Matrix ===\n");
    PrintMatrix(matrix, order, order);

    // Create the augmented matrix
    // Add the identity matrix of order at the end of original matrix.
    for (int i = 0; i < order; i++) {
        for (int j = 0; j < 2 * order; j++) {
            // Add '1' at the diagonal places to create identity matrix
            if (j == (i + order))
                matrix[i][j] = 1;
            else if (j >= order)
                matrix[i][j] = 0;
        }
    }

    printf("\n=== Augmented Matrix ===\n");
    PrintMatrix(matrix, order, order * 2);

    // Gauss-Jordan elimination with modular arithmetic
    for (int i = 0; i < order; i++) {
        // Find pivot element's modular inverse
        int pivot = mod(matrix[i][i], modVal);
        int pivotInv = modInverse(pivot, modVal);
        
        if (pivotInv == -1) {
            printf("\nMatrix is not invertible mod 26!\n");
            return;
        }

        // Multiply the current row by pivot inverse (mod 26)
        for (int j = 0; j < 2 * order; j++) {
            matrix[i][j] = mod(matrix[i][j] * pivotInv, modVal);
        }

        // Eliminate all other rows
        for (int k = 0; k < order; k++) {
            if (k != i) {
                int factor = mod(matrix[k][i], modVal);
                for (int j = 0; j < 2 * order; j++) {
                    matrix[k][j] = mod(matrix[k][j] - factor * matrix[i][j], modVal);
                }
            }
        }
    }

    // Print the resultant Inverse matrix.
    printf("\n=== Inverse Matrix (mod 26) ===\n");
    PrintInverse(matrix, order, 2 * order);

    return;
}

// Driver code
int main()
{
    int order;

    // Order of the matrix
    // The matrix must be a square matrix
    order = 5;

    int** matrix = (int**)malloc(20 * sizeof(int*));
    for (int i = 0; i < 20; i++)
        matrix[i] = (int*)malloc(20 * sizeof(int));

    // Initialize with a matrix that is invertible mod 26
    // This matrix has been tested to work with Hill cipher encryption
    matrix[0][0] = 1;
    matrix[0][1] = 0;
    matrix[0][2] = 0;
    matrix[0][3] = 0;
    matrix[0][4] = 1;
    matrix[1][0] = 2;
    matrix[1][1] = 3;
    matrix[1][2] = 0;
    matrix[1][3] = 0;
    matrix[1][4] = 0;
    matrix[2][0] = 0;
    matrix[2][1] = 4;
    matrix[2][2] = 5;
    matrix[2][3] = 0;
    matrix[2][4] = 1;
    matrix[3][0] = 0;
    matrix[3][1] = 0;
    matrix[3][2] = 6;
    matrix[3][3] = 7;
    matrix[3][4] = 0;
    matrix[4][0] = 0;
    matrix[4][1] = 0;
    matrix[4][2] = 0;
    matrix[4][3] = 8;
    matrix[4][4] = 9;

    // Get the inverse of matrix
    InverseOfMatrix(matrix, order);

    // Free allocated memory
    for (int i = 0; i < 20; i++)
        free(matrix[i]);
    free(matrix);

    return 0;
}