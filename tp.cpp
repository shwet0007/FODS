// 
#include <iostream>
using namespace std;

int main() {
    int rows, cols;

    cout << "Enter number of rows: ";
    cin >> rows;
    cout << "Enter number of columns: ";
    cin >> cols;

    int matrix[10][10]; 
    int sparse[100][3]; 
    int transpose[100][3]; 

    cout << "Enter elements of the matrix:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cin >> matrix[i][j];
        }
    }

    int k = 0;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (matrix[i][j] != 0) {
                sparse[k][0] = i;     
                sparse[k][1] = j;     
                sparse[k][2] = matrix[i][j];
                k++;
            }
        }
    }

 
    cout << "\nSparse Matrix (row col value):\n";
    for (int i = 0; i < k; i++) {
        cout << sparse[i][0] << " "
             << sparse[i][1] << " "
             << sparse[i][2] << "\n";
    }


    int t = 0;
    for (int col = 0; col < cols; col++) {
        for (int i = 0; i < k; i++) {
            if (sparse[i][1] == col) {
                transpose[t][0] = sparse[i][1]; 
                transpose[t][1] = sparse[i][0];
                transpose[t][2] = sparse[i][2];
                t++;
            }
        }
    }

    cout << "\nTranspose of Sparse Matrix (row col value):\n";
    for (int i = 0; i < t; i++) {
        cout << transpose[i][0] << " "
             << transpose[i][1] << " "
             << transpose[i][2] << "\n";
    }

    return 0;
}
