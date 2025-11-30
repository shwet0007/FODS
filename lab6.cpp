#include <iostream>
using namespace std;


class PolynomialArray {
    int coeff[20], exp[20];  
    int terms;              

public:
    void readPolynomial() {
        cout << "Enter number of terms: ";
        cin >> terms;
        cout << "Enter coefficient and exponent for each term:\n";
        for (int i = 0; i < terms; i++) {
            cout << "Coeff: ";
            cin >> coeff[i];
            cout << "Exp: ";
            cin >> exp[i];
        }
    }

    void display() {
        for (int i = 0; i < terms; i++) {
            cout << coeff[i] << "x^" << exp[i];
            if (i != terms - 1) cout << " + ";
        }
        cout << endl;
    }


    void add(PolynomialArray p2, PolynomialArray &result) {
        int i = 0, j = 0, k = 0;
        while (i < terms && j < p2.terms) {
            if (exp[i] == p2.exp[j]) {
                result.coeff[k] = coeff[i] + p2.coeff[j];
                result.exp[k] = exp[i];
                i++; j++; k++;
            } else if (exp[i] > p2.exp[j]) {
                result.coeff[k] = coeff[i];
                result.exp[k] = exp[i];
                i++; k++;
            } else {
                result.coeff[k] = p2.coeff[j];
                result.exp[k] = p2.exp[j];
                j++; k++;
            }
        }
        while (i < terms) {
            result.coeff[k] = coeff[i];
            result.exp[k] = exp[i];
            i++; k++;
        }
        while (j < p2.terms) {
            result.coeff[k] = p2.coeff[j];
            result.exp[k] = p2.exp[j];
            j++; k++;
        }
        result.terms = k;
    }


    void multiply(PolynomialArray p2, PolynomialArray &result) {
        result.terms = 0;
        for (int i = 0; i < terms; i++) {
            for (int j = 0; j < p2.terms; j++) {
                int c = coeff[i] * p2.coeff[j];
                int e = exp[i] + p2.exp[j];

                // check if exponent already exists
                bool found = false;
                for (int k = 0; k < result.terms; k++) {
                    if (result.exp[k] == e) {
                        result.coeff[k] += c;
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    result.coeff[result.terms] = c;
                    result.exp[result.terms] = e;
                    result.terms++;
                }
            }
        }
    }
};


struct Term {
    int coeff;
    int exp;
};

class PolynomialStruct {
    Term terms[20];  
    int n;           
public:
    void readPolynomial() {
        cout << "Enter number of terms: ";
        cin >> n;
        cout << "Enter coefficient and exponent for each term:\n";
        for (int i = 0; i < n; i++) {
            cout << "Coeff: ";
            cin >> terms[i].coeff;
            cout << "Exp: ";
            cin >> terms[i].exp;
        }
    }

    void display() {
        for (int i = 0; i < n; i++) {
            cout << terms[i].coeff << "x^" << terms[i].exp;
            if (i != n - 1) cout << " + ";
        }
        cout << endl;
    }

    void add(PolynomialStruct p2, PolynomialStruct &result) {
        int i = 0, j = 0, k = 0;
        while (i < n && j < p2.n) {
            if (terms[i].exp == p2.terms[j].exp) {
                result.terms[k].coeff = terms[i].coeff + p2.terms[j].coeff;
                result.terms[k].exp = terms[i].exp;
                i++; j++; k++;
            } else if (terms[i].exp > p2.terms[j].exp) {
                result.terms[k] = terms[i];
                i++; k++;
            } else {
                result.terms[k] = p2.terms[j];
                j++; k++;
            }
        }
        while (i < n) result.terms[k++] = terms[i++];
        while (j < p2.n) result.terms[k++] = p2.terms[j++];
        result.n = k;
    }

    void multiply(PolynomialStruct p2, PolynomialStruct &result) {
        result.n = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < p2.n; j++) {
                int c = terms[i].coeff * p2.terms[j].coeff;
                int e = terms[i].exp + p2.terms[j].exp;

                // check if exponent already exists
                bool found = false;
                for (int k = 0; k < result.n; k++) {
                    if (result.terms[k].exp == e) {
                        result.terms[k].coeff += c;
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    result.terms[result.n].coeff = c;
                    result.terms[result.n].exp = e;
                    result.n++;
                }
            }
        }
    }
};

int main() {
    cout << "Polynomial Representation using Arrays:\n";
    PolynomialArray p1, p2, sumArr, prodArr;
    p1.readPolynomial();
    p2.readPolynomial();

    cout << "\nP1: "; p1.display();
    cout << "P2: "; p2.display();

    p1.add(p2, sumArr);
    cout << "\nSum (Array Representation): "; sumArr.display();

    p1.multiply(p2, prodArr);
    cout << "Product (Array Representation): "; prodArr.display();


    cout << "\n\nPolynomial Representation using Structures:\n";
    PolynomialStruct s1, s2, sumStruct, prodStruct;
    s1.readPolynomial();
    s2.readPolynomial();

    cout << "\nS1: "; s1.display();
    cout << "S2: "; s2.display();

    s1.add(s2, sumStruct);
    cout << "\nSum (Structs): "; sumStruct.display();

    s1.multiply(s2, prodStruct);
    cout << "Product (Structs): "; prodStruct.display();

    return 0;
}
