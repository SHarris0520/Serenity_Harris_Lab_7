#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX 20
#define NUM_THREADS 10

int matA[MAX][MAX];
int matB[MAX][MAX];

int matSumResult[MAX][MAX];
int matDiffResult[MAX][MAX];
int matProductResult[MAX][MAX];

typedef struct {
    int start_row;
    int end_row;
} ThreadArgs;

void fillMatrix(int matrix[MAX][MAX]) {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            matrix[i][j] = rand() % 10 + 1;
        }
    }
}

void printMatrix(int matrix[MAX][MAX]) {
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++) {
            printf("%5d", matrix[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// Fetches the appropriate row range from the argument, and sets
// the cells of matSumResult to the sum of matA and matB.
void* computeSum(void* args) {
    ThreadArgs* range = (ThreadArgs*)args;
    for (int i = range->start_row; i < range->end_row; i++) {
        for (int j = 0; j < MAX; j++) {
            matSumResult[i][j] = matA[i][j] + matB[i][j];
        }
    }
    free(range);
    return NULL;
}

// Fetches the appropriate row range from the argument, and sets
// the cells of matDiffResult to the difference of matA and matB.
void* computeDiff(void* args) {
    ThreadArgs* range = (ThreadArgs*)args;
    for (int i = range->start_row; i < range->end_row; i++) {
        for (int j = 0; j < MAX; j++) {
            matDiffResult[i][j] = matA[i][j] - matB[i][j];
        }
    }
    free(range);
    return NULL;
}

// Fetches the appropriate row range from the argument, and sets
// the cells of matProductResult to the inner product of matA and matB.
void* computeProduct(void* args) {
    ThreadArgs* range = (ThreadArgs*)args;
    for (int i = range->start_row; i < range->end_row; i++) {
        for (int j = 0; j < MAX; j++) {
            int sum = 0;
            for (int k = 0; k < MAX; k++) {
                sum += matA[i][k] * matB[k][j];
            }
            matProductResult[i][j] = sum;
        }
    }
    free(range);
    return NULL;
}

int main() {
    srand(time(0));  // Do Not Remove. Just ignore and continue below.

    // 1. Fill the matrices (matA and matB) with random values.
    fillMatrix(matA);
    fillMatrix(matB);

    // 2. Print the initial matrices.
    printf("Matrix A:\n");
    printMatrix(matA);
    printf("Matrix B:\n");
    printMatrix(matB);

    // 3. Create pthread_t objects for our 10 threads.
    pthread_t threads[NUM_THREADS];
    int rows_per_thread = MAX / NUM_THREADS;

    // 4. Create 10 threads for Sum (2 rows per thread).
    for (int i = 0; i < NUM_THREADS; i++) {
        ThreadArgs* args = (ThreadArgs*)malloc(sizeof(ThreadArgs));
        args->start_row = i * rows_per_thread;
        args->end_row = (i + 1) * rows_per_thread;
        pthread_create(&threads[i], NULL, computeSum, (void*)args);
    }
    // 5. Wait for all 10 threads to finish.
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Create 10 threads for Difference.
    for (int i = 0; i < NUM_THREADS; i++) {
        ThreadArgs* args = (ThreadArgs*)malloc(sizeof(ThreadArgs));
        args->start_row = i * rows_per_thread;
        args->end_row = (i + 1) * rows_per_thread;
        pthread_create(&threads[i], NULL, computeDiff, (void*)args);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Create 10 threads for Product.
    for (int i = 0; i < NUM_THREADS; i++) {
        ThreadArgs* args = (ThreadArgs*)malloc(sizeof(ThreadArgs));
        args->start_row = i * rows_per_thread;
        args->end_row = (i + 1) * rows_per_thread;
        pthread_create(&threads[i], NULL, computeProduct, (void*)args);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // 6. Print the results.
    printf("Results:\n");
    printf("Sum:\n");
    printMatrix(matSumResult);
    printf("Difference:\n");
    printMatrix(matDiffResult);
    printf("Product:\n");
    printMatrix(matProductResult);

    return 0;
}