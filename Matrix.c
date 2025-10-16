#include <stdio.h>

#define SIZE 10  
void inputMatrix(int matrix[SIZE][SIZE], int rows, int cols) {
    printf("Enter elements of the matrix (%d x %d):\n", rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", &matrix[i][j]);
        }
    }
}

void printMatrix(int matrix[SIZE][SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

void addMatrices(int a[SIZE][SIZE], int b[SIZE][SIZE], int result[SIZE][SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
}

void multiplyMatrices(int a[SIZE][SIZE], int b[SIZE][SIZE], int result[SIZE][SIZE], int r1, int c1, int c2) {
    for (int i = 0; i < r1; i++) {
        for (int j = 0; j < c2; j++) {
            result[i][j] = 0;
            for (int k = 0; k < c1; k++) {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

void transposeMatrix(int matrix[SIZE][SIZE], int result[SIZE][SIZE], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            result[j][i] = matrix[i][j];
        }
    }
}

int main() {
    int a[SIZE][SIZE], b[SIZE][SIZE], result[SIZE][SIZE];
    int rows, cols, choice;

    printf("Enter number of rows and columns of matrices: ");
    scanf("%d %d", &rows, &cols);

    printf("\nEnter elements of Matrix A:\n");
    inputMatrix(a, rows, cols);

    printf("\nEnter elements of Matrix B:\n");
    inputMatrix(b, rows, cols);

    do {
        printf("\nMatrix Operations Menu:\n");
        printf("1. Addition\n");
        printf("2. Multiplication\n");
        printf("3. Transpose (of Matrix A)\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addMatrices(a, b, result, rows, cols);
                printf("\nResult of Matrix Addition:\n");
                printMatrix(result, rows, cols);
                break;

            case 2:
                multiplyMatrices(a, b, result, rows, cols, cols);
                printf("\nResult of Matrix Multiplication:\n");
                printMatrix(result, rows, cols);
                break;

            case 3:
                transposeMatrix(a, result, rows, cols);
                printf("\nTranspose of Matrix A:\n");
                printMatrix(result, cols, rows);
                break;

            case 4:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice! Try again.\n");
        }

    } while (choice != 4);

    return 0;
}