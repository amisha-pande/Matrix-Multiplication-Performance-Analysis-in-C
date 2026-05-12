//Name: Amisha Pande
//Student Number: 0772083

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Row-major means element (i, j) is stored at:
//  data[i * cols + j]
typedef struct {
    int rows;
    int cols;
    double *data;
} Matrix;

/*
  Print an error message and terminate the program.
  Used for unrecoverable errors such as bad input files
  or memory allocation failures.
 */
void die(const char *msg) {
    fprintf(stderr, "%s\n", msg);
    exit(1);
}


// Return the value at position (r, c) in matrix m.
double get(const Matrix *m, int r, int c) {
    return m->data[r * m->cols + c];
}


// Set the value at position (r, c) in matrix m.
 
void set(Matrix *m, int r, int c, double val) {
    m->data[r * m->cols + c] = val;
}


 /* Read a matrix from a text file.
 * This allows testing with different matrix sizes
 * and avoids recompiling the program for new data.
 */
Matrix read_matrix(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (!fp)
        die("Error opening matrix file");

    Matrix m;

    //Read matrix dimensions 
    if (fscanf(fp, "%d %d", &m.rows, &m.cols) != 2)
        die("Invalid matrix file format");

    // Allocate memory for matrix elements 
    m.data = malloc(sizeof(double) * m.rows * m.cols);
    if (!m.data)
        die("Memory allocation failed");

    // Read matrix values 
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            if (fscanf(fp, "%lf", &m.data[i * m.cols + j]) != 1)
                die("Invalid matrix data");
        }
    }

    fclose(fp);
    return m;
}


// Allocate a matrix initialized to zero.
// Used to store the result of matrix multiplication.

Matrix alloc_zero_matrix(int rows, int cols) {
    Matrix m;
    m.rows = rows;
    m.cols = cols;

    // calloc initializes memory to zero 
    m.data = calloc(rows * cols, sizeof(double));
    if (!m.data)
        die("Memory allocation failed");

    return m;
}


 // Free dynamically allocated memory associated with a matrix.

void free_matrix(Matrix *m) {
    free(m->data);
    m->data = NULL;
}

 // Perform matrix multiplication:
// This uses the standard triple-nested loop
void multiply(const Matrix *A, const Matrix *B, Matrix *C) {
    for (int i = 0; i < A->rows; i++) {
        for (int j = 0; j < B->cols; j++) {
            double sum = 0.0;
            for (int k = 0; k < A->cols; k++) {
                sum += get(A, i, k) * get(B, k, j);
            }
            set(C, i, j, sum);
        }
    }
}


 // Main:
/* Reads matrices from files
  Repeats multiplication a specified number of times
  Measures execution time using a high-resolution timer
 */
int main(int argc, char *argv[]) {

    // Expect exactly 3 command-line arguments 
    if (argc != 4) {
        fprintf(stderr,
            "Usage: %s left_matrix right_matrix repetitions\n", argv[0]);
        return 1;
    }

    // Convert repetition count from string to integer 
    int reps = atoi(argv[3]);
    if (reps <= 0)
        die("Repetitions must be positive");

    // Read input matrices from files 
    Matrix A = read_matrix(argv[1]);
    Matrix B = read_matrix(argv[2]);

    // Ensure matrix dimensions are compatible 
    if (A.cols != B.rows) {
        fprintf(stderr,
            "Dimension mismatch: A is %dx%d, B is %dx%d\n",
            A.rows, A.cols, B.rows, B.cols);
        return 2;
    }

    // Allocate result matrix 
    Matrix C = alloc_zero_matrix(A.rows, B.cols);

    // Start high-resolution timing 
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    
     // Repeats the multiplication many times to obtain a measurable runtime for performance analysis.
    
    for (int i = 0; i < reps; i++) {
        multiply(&A, &B, &C);
    }

    // Stop timing 
    clock_gettime(CLOCK_MONOTONIC, &end);

    // Compute elapsed time in seconds 
    double elapsed =
        (end.tv_sec - start.tv_sec) +
        (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("Matrix A: %dx%d\n", A.rows, A.cols);
    printf("Matrix B: %dx%d\n", B.rows, B.cols);
    printf("Repetitions: %d\n", reps);
    printf("Elapsed time (seconds): %.6f\n", elapsed);

    free_matrix(&A);
    free_matrix(&B);
    free_matrix(&C);

    return 0;
}
