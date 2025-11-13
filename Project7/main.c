#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000      
#define MAX_VALUE 1000000
#define RUNS 10        


long long insertionSort(int arr[], int n) {
    long long compareCount = 0;
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && (++compareCount && arr[j] > key)) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
    return compareCount;
}


long long shellSort_basic(int arr[], int n) {
    long long compareCount = 0;
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j = i;
            while (j >= gap && (++compareCount && arr[j - gap] > temp)) {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            arr[j] = temp;
        }
    }
    return compareCount;
}


long long shellSort_knuth(int arr[], int n) {
    long long compareCount = 0;

    int gap = 1;
    while (gap < n / 3)
        gap = 3 * gap + 1;

    for (; gap > 0; gap = (gap - 1) / 3) {
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j = i;
            while (j >= gap && (++compareCount && arr[j - gap] > temp)) {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            arr[j] = temp;
        }
    }
    return compareCount;
}


void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        arr[i] = rand() % (MAX_VALUE + 1);
}


int main() {
    srand(time(NULL));

    int* data = (int*)malloc(sizeof(int) * SIZE);
    int* temp = (int*)malloc(sizeof(int) * SIZE);

    long long totalInsertion = 0;
    long long totalShellBasic = 0;
    long long totalShellKnuth = 0;

    for (int r = 0; r < RUNS; r++) {
        generateRandomArray(data, SIZE);

        for (int i = 0; i < SIZE; i++) temp[i] = data[i];
        totalInsertion += insertionSort(temp, SIZE);

        for (int i = 0; i < SIZE; i++) temp[i] = data[i];
        totalShellBasic += shellSort_basic(temp, SIZE);

        for (int i = 0; i < SIZE; i++) temp[i] = data[i];
        totalShellKnuth += shellSort_knuth(temp, SIZE);
    }

    printf("==== 평균 비교 횟수 (데이터 %d개, %d회 실행) ====\n", SIZE, RUNS);
    printf("삽입 정렬 평균 비교 횟수: %.0f\n", (double)totalInsertion / RUNS);
    printf("기본 쉘 정렬 평균 비교 횟수: %.0f\n", (double)totalShellBasic / RUNS);
    printf("최적 쉘 정렬(Knuth) 평균 비교 횟수: %.0f\n", (double)totalShellKnuth / RUNS);

    free(data);
    free(temp);
    return 0;
}
