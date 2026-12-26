#include <iostream>
#include <pthread.h>

const int K = 4;

int A[K][K] = {
    {10, 20, 30, 40},
    {15, 25, 35, 45},
    {50, 60, 70, 80},
    {12, 22, 32, 42}
};

int B[K][K] = {
    {1, 2, 3, 4},
    {5, 5, 5, 5},
    {10, 20, 30, 40},
    {2, 2, 2, 2}
};

int C[K][K];

void* subtract_row(void* arg) {
    int row = *(int*)arg;
    for (int j = 0; j < K; ++j) {
        C[row][j] = A[row][j] - B[row][j];
    }
    return nullptr;
}

void print_matrix(int M[K][K], const char* name) {
    std::cout << " Matrixx ( " << name << " ):\n";
    for (int i = 0; i < K; ++i) {
        for (int j = 0; j < K; ++j) 
            std::cout << M[i][j] << "\t";
        std::cout << "\n";
    }
    std::cout << "\n";
}

int main() {
    pthread_t threads[K];
    int rows[K];

    for (int i = 0; i < K; ++i) {
        rows[i] = i;
        pthread_create(&threads[i], nullptr, subtract_row, &rows[i]);
    }

    for (int i = 0; i < K; ++i) {
        pthread_join(threads[i], nullptr);
    }
s
    print_matrix(A, "A");
    print_matrix(B, "B");
    print_matrix(C, "C = A-B");

    return 0;
}
