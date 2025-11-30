// #include <iostream>
// #include <vector>
// #include <chrono>
// using namespace std;
// using namespace std::chrono;

// struct Term {
//     int row, col, val;
// };

// struct SparseMatrix {
//     vector<Term> mat; 
//     int rows, cols, terms;

//     void input() {
//         cout << "Enter rows, cols, non-zero terms: ";
//         cin >> rows >> cols >> terms;
//         mat.resize(terms+1);
//         mat[0] = {rows, cols, terms};
//         cout << "Enter row, col, value:\n";
//         for (int i = 1; i <= terms; i++) {
//             cin >> mat[i].row >> mat[i].col >> mat[i].val;
//         }
//     }

//     void display() {
//         cout << "\nRow Col Val\n";
//         for (int i = 0; i <= terms; i++) {
//             cout << mat[i].row << " " << mat[i].col << " " << mat[i].val << "\n";
//         }
//     }

//     // Simple Transpose
//     SparseMatrix simpleTranspose() {
//         SparseMatrix trans;
//         trans.rows = cols;
//         trans.cols = rows;
//         trans.terms = terms;
//         trans.mat.resize(terms+1);
//         trans.mat[0] = {cols, rows, terms};
//         int q = 1;
//         for (int col = 0; col < cols; col++) {
//             for (int i = 1; i <= terms; i++) {
//                 if (mat[i].col == col) {
//                     trans.mat[q++] = {mat[i].col, mat[i].row, mat[i].val};
//                 }
//             }
//         }
//         return trans;
//     }

//     // Fast Transpose
//     SparseMatrix fastTranspose() {
//         SparseMatrix trans;
//         trans.rows = cols;
//         trans.cols = rows;
//         trans.terms = terms;
//         trans.mat.resize(terms+1);
//         trans.mat[0] = {cols, rows, terms};

//         vector<int> count(cols, 0), pos(cols, 0);
//         for (int i = 1; i <= terms; i++) count[mat[i].col]++;
//         pos[0] = 1;
//         for (int i = 1; i < cols; i++) pos[i] = pos[i-1] + count[i-1];

//         for (int i = 1; i <= terms; i++) {
//             int col = mat[i].col;
//             int p = pos[col]++;
//             trans.mat[p] = {mat[i].col, mat[i].row, mat[i].val};
//         }
//         return trans;
//     }

//     // Addition of two sparse matrices
//     SparseMatrix add(SparseMatrix &b) {
//         SparseMatrix sum;
//         if (rows != b.rows || cols != b.cols) {
//             cout << "Addition not possible!\n";
//             return sum;
//         }
//         sum.rows = rows;
//         sum.cols = cols;
//         int i = 1, j = 1, k = 1;
//         sum.mat.resize(mat[0].val + b.mat[0].val + 1);

//         while (i <= mat[0].val && j <= b.mat[0].val) {
//             if (mat[i].row < b.mat[j].row ||
//                (mat[i].row == b.mat[j].row && mat[i].col < b.mat[j].col)) {
//                 sum.mat[k++] = mat[i++];
//             } else if (b.mat[j].row < mat[i].row ||
//                       (mat[i].row == b.mat[j].row && b.mat[j].col < mat[i].col)) {
//                 sum.mat[k++] = b.mat[j++];
//             } else {
//                 int val = mat[i].val + b.mat[j].val;
//                 if (val != 0) sum.mat[k++] = {mat[i].row, mat[i].col, val};
//                 i++; j++;
//             }
//         }
//         while (i <= mat[0].val) sum.mat[k++] = mat[i++];
//         while (j <= b.mat[0].val) sum.mat[k++] = b.mat[j++];

//         sum.terms = k-1;
//         sum.mat[0] = {rows, cols, sum.terms};
//         sum.mat.resize(sum.terms+1);
//         return sum;
//     }
// };

// int main() {
//     SparseMatrix A, B;

//     cout << "Enter first matrix:\n";
//     A.input();

//     cout << "\nOriginal Matrix:";
//     A.display();

//     auto start = high_resolution_clock::now();
//     SparseMatrix st = A.simpleTranspose();
//     auto stop = high_resolution_clock::now();
//     cout << "\nSimple Transpose:";
//     st.display();
//     cout << "Time: " << duration_cast<nanoseconds>(stop-start).count() << " ns\n";

//     start = high_resolution_clock::now();
//     SparseMatrix ft = A.fastTranspose();
//     stop = high_resolution_clock::now();
//     cout << "\nFast Transpose:";
//     ft.display();
//     cout << "Time: " << duration_cast<nanoseconds>(stop-start).count() << " ns\n";

//     cout << "\nEnter second matrix (for addition):\n";
//     B.input();
//     SparseMatrix sum = A.add(B);
//     cout << "\nAddition Result:";
//     sum.display();

//     return 0;
// }

// #include<iostream>
// using namespace std;

// # define MAX 100

// struct SparseMatrix{
//     int data[MAX][3];
//     int rows, cols,num;
// };

// void createSparse(SparseMatrix &s) {
//     cout<<"Enter rows,cols and Number of non zero elements: ";
//     cin>> s.rows>> s.cols>> s.num;
    
//     cout<< "Enter row, col and value for each non-zero element: \n";
//     for (int i=1; i<=s.num; i++){
//         cin>> s.data[i][0]>> s.data[i][1]>> s.data[i][2];
//     }

//     s.data[0][0]= s.rows;
//     s.data[0][1]= s.cols;
//     s.data[0][2]= s.num;
// }

// void displaySparse(SparseMatrix s){
//     cout<< "\n Row \t col\t value\n";
//     for(int i=0; i<=s.num; i++){
//         cout<< s.data[i][0]<< "\t"<< s.data[i][1]<< "\t"<< s.data[i][2]<< endl;
//     }
// }

// SparseMatrix simpleTranspose(SparseMatrix s){
//     SparseMatrix t;
//     t.rows = s.cols;
//     t.cols = s.rows;
//     t.num= s.num;

//     t.data[0][0]= s.cols;
//     t.data[0][1]= s.rows;
//     t.data[0][2]= s.num;

//     int k=1;
//     for(int col=0; col<s.cols; col++){
//         for(int i=1; i<=s.num; i++){
//             if(s.data[i][1]==col){
//                 t.data[k][0]= s.data[i][1];
//                 t.data[k][1]= s.data[i][0];
//                 t.data[k][2]= s.data[i][2];
//                 k++;
//             }
//         }
//     }
//     return t;
// }

// SparseMatrix fastTranspose(SparseMatrix s){
//     SparseMatrix t;
//     int row_terms[MAX], starting_pos[MAX];
//     int i,j;

//     t.rows= s. cols;
//     t.cols= s.rows;
//     t.num= s.num;

//     for(i=0;i<s.cols; i++)
//         row_terms[i] = 0;
//     for(i=1; i<=s.num; i++)
//         row_terms[s.data[i][1]]++;

//     starting_pos[0] = 1;
//     for(i=1; i<s.cols; i++)
//         starting_pos[i] = starting_pos[i-1] + row_terms[i-1];

//     for(i=1; i<=s.num; i++){
//         j = starting_pos[s.data[i][1]]++;
//         t.data[j][0] = s.data[i][1];
//         t.data[j][1] = s.data[i][0];
//         t.data[j][2] = s.data[i][2];
//     }

//     return t;
// }

// SparseMatrix addSparse(SparseMatrix a, SparseMatrix b) {
//     SparseMatrix c;
//     if (a.rows != b.rows || a.cols != b.cols) {
//         cout << "Matrices dimensions mismatch!" << endl;
//         c.num = 0;
//         return c;
//     }

//     c.rows = a.rows;
//     c.cols = a.cols;
//     int i = 1, j = 1, k = 1;

//     while (i <= a.num && j <= b.num) {
//         if (a.data[i][0] < b.data[j][0] ||
//            (a.data[i][0] == b.data[j][0] && a.data[i][1] < b.data[j][1])) {
//             c.data[k][0] = a.data[i][0];
//             c.data[k][1] = a.data[i][1];
//             c.data[k][2] = a.data[i][2];
//             i++; k++;
//         }
//         else if (a.data[i][0] == b.data[j][0] && a.data[i][1] == b.data[j][1]) {
//             int sumVal = a.data[i][2] + b.data[j][2];
//             if (sumVal != 0) {  // avoid storing zero
//                 c.data[k][0] = a.data[i][0];
//                 c.data[k][1] = a.data[i][1];
//                 c.data[k][2] = sumVal;
//                 k++;
//             }
//             i++; j++;
//         }
//         else {
//             c.data[k][0] = b.data[j][0];
//             c.data[k][1] = b.data[j][1];
//             c.data[k][2] = b.data[j][2];
//             j++; k++;
//         }
//     }

//     // Copy remaining terms of a
//     while (i <= a.num) {
//         c.data[k][0] = a.data[i][0];
//         c.data[k][1] = a.data[i][1];
//         c.data[k][2] = a.data[i][2];
//         i++; k++;
//     }

//     // Copy remaining terms of b
//     while (j <= b.num) {
//         c.data[k][0] = b.data[j][0];
//         c.data[k][1] = b.data[j][1];
//         c.data[k][2] = b.data[j][2];
//         j++; k++;
//     }
//     c.num = k - 1;
//     c.data[0][0] = c.rows;
//     c.data[0][1] = c.cols;
//     c.data[0][2] = c.num;
//     return c;
// }

// int main(){
//     SparseMatrix s1, s2, st, ft,sum;
//     cout<< "\n--- create first sparse matrix---\n";
//     createSparse(s1);
//     cout<< "\n Tuple representation of first sparse matrix 1:\n";
//     displaySparse(s1);
//     cout<<"\n--- Simple Transpose of first sparse matrix ---\n";
//     st = simpleTranspose(s1);
//     displaySparse(st);
//     cout<<"\n--- Fast Transpose of first sparse matrix ---\n";
//     ft = fastTranspose(s1);
//     displaySparse(ft);
//     cout<<"\n--- create second sparse matrix---\n";
//     createSparse(s2);
//     cout<< "\n Tuple representation of second sparse matrix 2:\n";
//     displaySparse(s2);
//     cout<<"\n--- Addition of two sparse matrices ---\n";
//     sum = addSparse(s1, s2);
//     displaySparse(sum);

//     return 0;
// }

#include <iostream>
using namespace std;

int main() {
    int rows, cols;

    // Input size of matrix
    cout << "Enter number of rows: ";
    cin >> rows;
    cout << "Enter number of columns: ";
    cin >> cols;

    int matrix[10][10]; // normal matrix (limit 10x10 for simplicity)
    int sparse[100][3]; // sparse matrix (row, col, value)
    int transpose[100][3]; // transpose sparse matrix

    // Input matrix elements
    cout << "Enter elements of the matrix:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cin >> matrix[i][j];
        }
    }

    // Convert to sparse
    int k = 0; // counter for non-zero elements
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (matrix[i][j] != 0) {
                sparse[k][0] = i;       // row index
                sparse[k][1] = j;       // column index
                sparse[k][2] = matrix[i][j]; // value
                k++;
            }
        }
    }

    // Print sparse matrix
    cout << "\nSparse Matrix (row col value):\n";
    for (int i = 0; i < k; i++) {
        cout << sparse[i][0] << " "
             << sparse[i][1] << " "
             << sparse[i][2] << "\n";
    }

    // Transpose sparse matrix
    int t = 0; // counter for transpose
    for (int col = 0; col < cols; col++) {
        for (int i = 0; i < k; i++) {
            if (sparse[i][1] == col) {
                transpose[t][0] = sparse[i][1]; // swap row and col
                transpose[t][1] = sparse[i][0];
                transpose[t][2] = sparse[i][2]; // value remains same
                t++;
            }
        }
    }

    // Print transpose of sparse matrix
    cout << "\nTranspose of Sparse Matrix (row col value):\n";
    for (int i = 0; i < t; i++) {
        cout << transpose[i][0] << " "
             << transpose[i][1] << " "
             << transpose[i][2] << "\n";
    }

    return 0;
}