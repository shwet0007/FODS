#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

class Search {
    vector<int> arr;
    int n;

public:
    Search(int size) {
        n = size;
        arr.resize(n);
    }

    void inputArray() {
        cout << "Enter " << n << " elements:\n";
        for (int i = 0; i < n; i++) {
            cin >> arr[i];
        }
    }

    void displayArray() {
        cout << "Array elements: ";
        for (int x : arr) cout << x << " ";
        cout << endl;
    }

    // Linear Search
    int linearSearch(int key, int &comparisons) {
        comparisons = 0;
        for (int i = 0; i < n; i++) {
            comparisons++;
            if (arr[i] == key) return i;
        }
        return -1;
    }

    // Sentinel Search
    int sentinelSearch(int key, int &comparisons) {
        comparisons = 0;
        int last = arr[n - 1];
        arr[n - 1] = key; // sentinel
        int i = 0;
        while (true) {
            comparisons++;
            if (arr[i] == key) break;
            i++;
        }
        arr[n - 1] = last; // restore
        if (i < n - 1 || arr[n - 1] == key) return i;
        return -1;
    }

    int binarySearch(int key, int &comparisons) {
        comparisons = 0;
        int low = 0, high = n - 1;
        while (low <= high) {
            comparisons++;
            int mid = (low + high) / 2;
            if (arr[mid] == key) return mid;
            else if (arr[mid] < key) low = mid + 1;
            else high = mid - 1;
        }
        return -1;
    }

    // Fibonacci Search (works only on sorted array)
    int fibonacciSearch(int key, int &comparisons) {
        comparisons = 0;

        // Initialize fibonacci numbers
        int fibMMm2 = 0; // (m-2)'th Fibonacci
        int fibMMm1 = 1; // (m-1)'th Fibonacci
        int fibM = fibMMm2 + fibMMm1; // m'th Fibonacci

        // Find the smallest Fibonacci >= n
        while (fibM < n) {
            fibMMm2 = fibMMm1;
            fibMMm1 = fibM;
            fibM = fibMMm2 + fibMMm1;
        }

        int offset = -1;

        while (fibM > 1) {
            int i = min(offset + fibMMm2, n - 1);
            comparisons++;
            if (arr[i] < key) {
                fibM = fibMMm1;
                fibMMm1 = fibMMm2;
                fibMMm2 = fibM - fibMMm1;
                offset = i;
            } else if (arr[i] > key) {
                fibM = fibMMm2;
                fibMMm1 = fibMMm1 - fibMMm2;
                fibMMm2 = fibM - fibMMm1;
            } else {
                return i;
            }
        }

        // Compare last element
        if (fibMMm1 && arr[offset + 1] == key) {
            comparisons++;
            return offset + 1;
        }

        return -1;
    }

    void sortArray() {
        sort(arr.begin(), arr.end());
    }
};

int main() {
    int n, choice, key, result, comparisons;
    cout << "Enter size of array: ";
    cin >> n;

    Search obj(n);
    obj.inputArray();

    do {
        cout << "\n--- Menu ---\n";
        cout << "1. Display Array\n";
        cout << "2. Linear Search\n";
        cout << "3. Sentinel Search\n";
        cout << "4. Binary Search (requires sorted array)\n";
        cout << "5. Fibonacci Search (requires sorted array)\n";
        cout << "6. Sort Array\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                obj.displayArray();
                break;

            case 2:
                cout << "Enter key to search: ";
                cin >> key;
                result = obj.linearSearch(key, comparisons);
                if (result != -1) cout << "Key found at index " << result << endl;
                else cout << "Key not found.\n";
                cout << "Comparisons made: " << comparisons << endl;
                break;

            case 3:
                cout << "Enter key to search: ";
                cin >> key;
                result = obj.sentinelSearch(key, comparisons);
                if (result != -1) cout << "Key found at index " << result << endl;
                else cout << "Key not found.\n";
                cout << "Comparisons made: " << comparisons << endl;
                break;

            case 4:
                cout << "Enter key to search: ";
                cin >> key;
                result = obj.binarySearch(key, comparisons);
                if (result != -1) cout << "Key found at index " << result << endl;
                else cout << "Key not found.\n";
                cout << "Comparisons made: " << comparisons << endl;
                break;

            case 5:
                cout << "Enter key to search: ";
                cin >> key;
                result = obj.fibonacciSearch(key, comparisons);
                if (result != -1) cout << "Key found at index " << result << endl;
                else cout << "Key not found.\n";
                cout << "Comparisons made: " << comparisons << endl;
                break;

            case 6:
                obj.sortArray();
                cout << "Array sorted.\n";
                break;

            case 0:
                cout << "Exiting...\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
