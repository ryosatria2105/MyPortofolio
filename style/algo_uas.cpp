#include <iostream>
#include <chrono>
using namespace std;
using namespace std::chrono;

void bubbleSort(int arr[], int n) {
    for(int i = 0; i < n-1; ++i)
        for(int j = 0; j < n-i-1; ++j)
            if(arr[j] > arr[j+1])
                swap(arr[j], arr[j+1]);
}

void selectionSort(int arr[], int n) {
    for(int i = 0; i < n-1; ++i) {
        int minIdx = i;
        for(int j = i+1; j < n; ++j)
            if(arr[j] < arr[minIdx])
                minIdx = j;
        swap(arr[i], arr[minIdx]);
    }
}

void insertionSort(int arr[], int n) {
    for(int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;
        while(j >= 0 && arr[j] > key) {
            arr[j+1] = arr[j];
            j--;
        }
        arr[j+1] = key;
    }
}

void merge(int arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    int L[n1], R[n2];
    for(int i = 0; i < n1; i++) L[i] = arr[l + i];
    for(int j = 0; j < n2; j++) R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while(i < n1 && j < n2)
        arr[k++] = (L[i] <= R[j]) ? L[i++] : R[j++];
    
    while(i < n1) arr[k++] = L[i++];
    while(j < n2) arr[k++] = R[j++];
}

void mergeSort(int arr[], int l, int r) {
    if(l < r) {
        int m = l + (r-l)/2;
        mergeSort(arr, l, m);
        mergeSort(arr, m+1, r);
        merge(arr, l, m, r);
    }
}

void copyArray(int src[], int dest[], int n) {
    for(int i = 0; i < n; ++i) dest[i] = src[i];
}

int main() {
    const int n = 1000;
    int data[n], arr[n];

    // Generate random data
    srand(time(0));
    for(int i = 0; i < n; ++i) data[i] = rand() % 10000;

    // Bubble Sort
    copyArray(data, arr, n);
    auto start = high_resolution_clock::now();
    bubbleSort(arr, n);
    auto end = high_resolution_clock::now();
    cout << "Bubble Sort Time: " << duration_cast<milliseconds>(end - start).count() << " ms\n";

    // Selection Sort
    copyArray(data, arr, n);
    start = high_resolution_clock::now();
    selectionSort(arr, n);
    end = high_resolution_clock::now();
    cout << "Selection Sort Time: " << duration_cast<milliseconds>(end - start).count() << " ms\n";

    // Insertion Sort
    copyArray(data, arr, n);
    start = high_resolution_clock::now();
    insertionSort(arr, n);
    end = high_resolution_clock::now();
    cout << "Insertion Sort Time: " << duration_cast<milliseconds>(end - start).count() << " ms\n";

    // Merge Sort
    copyArray(data, arr, n);
    start = high_resolution_clock::now();
    mergeSort(arr, 0, n-1);
    end = high_resolution_clock::now();
    cout << "Merge Sort Time: " << duration_cast<milliseconds>(end - start).count() << " ms\n";

    return 0;
}
