#include <iostream>
using namespace std;

// Function to get index for Row-Major
int rowMajorIndex(int row, int col, int totalCols) {
    return row * totalCols + col;
}

// Function to get index for Column-Major
int colMajorIndex(int row, int col, int totalRows) {
    return col * totalRows + row;
}

// Function to insert element at given row and col
void insertElement(int arr[], int row, int col, int rows, int cols, int value, bool rowMajor = true) {
    int index = (rowMajor) ? rowMajorIndex(row, col, cols) : colMajorIndex(row, col, rows);
    arr[index] = value;
}

// Function to delete element (set to 0 for simplicity)
void deleteElement(int arr[], int row, int col, int rows, int cols, bool rowMajor = true) {
    int index = (rowMajor) ? rowMajorIndex(row, col, cols) : colMajorIndex(row, col, rows);
    arr[index] = 0; // just resetting value
}

// Function to merge two arrays
void mergeArrays(int arr1[], int arr2[], int merged[], int size1, int size2) {
    for (int i = 0; i < size1; i++)
        merged[i] = arr1[i];
    for (int i = 0; i < size2; i++)
        merged[size1 + i] = arr2[i];
}

// Function to print array with addresses
void printArray(int arr[], int rows, int cols, bool rowMajor = true) {
    cout << (rowMajor ? "\nRow-Major Format:" : "\nColumn-Major Format:") << endl;

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            int index = (rowMajor) ? rowMajorIndex(r, c, cols) : colMajorIndex(r, c, rows);
            cout << arr[index] << "(" << (arr + index) << ")  ";
        }
        cout << endl;
    }
}

int main() {
    int rows = 2, cols = 3;
    int arr[6] = {0}; // Simulate 2x3 matrix using 1D array

    // Insert elements
    insertElement(arr, 0, 0, rows, cols, 10);
    insertElement(arr, 0, 1, rows, cols, 20);
    insertElement(arr, 0, 2, rows, cols, 30);
    insertElement(arr, 1, 0, rows, cols, 40);
    insertElement(arr, 1, 1, rows, cols, 50);
    insertElement(arr, 1, 2, rows, cols, 60);

    // Print both row-major and column-major
    printArray(arr, rows, cols, true);
    printArray(arr, rows, cols, false);

    // Delete element (set to 0)
    cout << "\nAfter deleting element at (0,1):" << endl;
    deleteElement(arr, 0, 1, rows, cols, true);
    printArray(arr, rows, cols, true);

    // Merge two arrays
    int arr2[6] = {1, 2, 3, 4, 5, 6};
    int merged[12];
    mergeArrays(arr, arr2, merged, 6, 6);

    cout << "\nMerged Array (1D):" << endl;
    for (int i = 0; i < 12; i++)
        cout << merged[i] << " ";
    cout << endl;

    return 0;
}
