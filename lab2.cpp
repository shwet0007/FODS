#include <iostream>
#include <string>
#include <chrono>
#include <cmath>
using namespace std;
using namespace chrono;

int gauss_rec = 0, gauss_mul = 0, gauss_add = 0;
int karatsuba_rec = 0, karo_mul = 0, karo_add = 0;

// Make both strings equal length
string makeEqualLength(string &a, string &b) {
    int len1 = a.size(), len2 = b.size();
    if (len1 < len2)
        a.insert(0, len2 - len1, '0');
    else if (len2 < len1)
        b.insert(0, len1 - len2, '0');
    return a.size() > b.size() ? a : b;
}

// Add two strings
string addStrings(string a, string b, int &addCounter) {
    makeEqualLength(a, b);
    string result = "";
    int carry = 0;
    for (int i = a.length() - 1; i >= 0; i--) {
        int sum = (a[i] - '0') + (b[i] - '0') + carry;
        carry = sum / 10;
        result = char(sum % 10 + '0') + result;
        addCounter++;
    }
    if (carry)
        result = char(carry + '0') + result;
    return result;
}

// Subtract two strings (assumes a >= b)
string subtractStrings(string a, string b, int &addCounter) {
    makeEqualLength(a, b);
    string result = "";
    int borrow = 0;
    for (int i = a.length() - 1; i >= 0; i--) {
        int sub = (a[i] - '0') - (b[i] - '0') - borrow;
        if (sub < 0) {
            sub += 10;
            borrow = 1;
        } else borrow = 0;
        result = char(sub + '0') + result;
        addCounter++;
    }
    size_t pos = result.find_first_not_of('0');
    return (pos != string::npos) ? result.substr(pos) : "0";
}

// Multiply single digits
string multiplySingleDigit(char a, char b, int &mulCounter) {
    mulCounter++;
    int res = (a - '0') * (b - '0');
    return to_string(res);
}

// Gauss multiplication (basic D&C)
string gaussMultiply(string x, string y) {
    makeEqualLength(x, y);
    int n = x.size();
    gauss_rec++;

    if (n == 1)
        return multiplySingleDigit(x[0], y[0], gauss_mul);

    int mid = n / 2;
    string a = x.substr(0, mid), b = x.substr(mid);
    string c = y.substr(0, mid), d = y.substr(mid);

    string ac = gaussMultiply(a, c);
    string bd = gaussMultiply(b, d);
    string ad = gaussMultiply(a, d);
    string bc = gaussMultiply(b, c);

    string adbc = addStrings(ad, bc, gauss_add);
    string acShift = ac + string(2 * (n - mid), '0');
    string adbcShift = adbc + string(n - mid, '0');

    return addStrings(addStrings(acShift, adbcShift, gauss_add), bd, gauss_add);
}

// Karatsuba multiplication
string karatsubaMultiply(string x, string y) {
    makeEqualLength(x, y);
    int n = x.size();
    karatsuba_rec++;

    if (n == 1)
        return multiplySingleDigit(x[0], y[0], karo_mul);

    int mid = n / 2;
    string a = x.substr(0, mid), b = x.substr(mid);
    string c = y.substr(0, mid), d = y.substr(mid);

    string ac = karatsubaMultiply(a, c);
    string bd = karatsubaMultiply(b, d);
    string ab = addStrings(a, b, karo_add);
    string cd = addStrings(c, d, karo_add);
    string abcd = karatsubaMultiply(ab, cd);
    string adbc = subtractStrings(abcd, addStrings(ac, bd, karo_add), karo_add);

    string acShift = ac + string(2 * (n - mid), '0');
    string adbcShift = adbc + string(n - mid, '0');

    return addStrings(addStrings(acShift, adbcShift, karo_add), bd, karo_add);
}

// Main function
int main() {
    string num1, num2;
    cout << "Enter first large number: ";
    cin >> num1;
    cout << "Enter second large number: ";
    cin >> num2;

    auto start1 = high_resolution_clock::now();
    string gaussResult = gaussMultiply(num1, num2);
    auto end1 = high_resolution_clock::now();

    auto start2 = high_resolution_clock::now();
    string karatsubaResult = karatsubaMultiply(num1, num2);
    auto end2 = high_resolution_clock::now();

    cout << "\n--- Gauss Multiplication ---\n";
    cout << "Result: " << gaussResult << "\n";
    cout << "Recursive Calls: " << gauss_rec << "\n";
    cout << "Multiplications: " << gauss_mul << "\n";
    cout << "Additions: " << gauss_add << "\n";
    cout << "Execution Time: " << duration_cast<microseconds>(end1 - start1).count() << " µs\n";

    cout << "\n--- Karatsuba Multiplication ---\n";
    cout << "Result: " << karatsubaResult << "\n";
    cout << "Recursive Calls: " << karatsuba_rec << "\n";
    cout << "Multiplications: " << karo_mul << "\n";
    cout << "Additions: " << karo_add << "\n";
    cout << "Execution Time: " << duration_cast<microseconds>(end2 - start2).count() << " µs\n";

    return 0;
}

