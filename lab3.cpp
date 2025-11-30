#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void minNotes(int amount, vector<int> denominations) {
    sort(denominations.rbegin(), denominations.rend()); // sort in descending order
    vector<int> result;

    for (int coin : denominations) {
        while (amount >= coin) {
            amount -= coin;
            result.push_back(coin);
        }
    }
    cout << "Minimum notes/coins needed:\n";
    for (int coin : result) {
        cout << coin << " ";
    }
    cout << "\nTotal count: " << result.size() << endl;
}
int main() {
    vector<int> denominations = {2000, 500, 200, 100, 50, 20, 10, 5, 2, 1};
    int amount;
    cout << "Enter amount: ";
    cin >> amount;
    minNotes(amount, denominations);
    return 0;
}

//pseudo code
MinNotes(amount, denominations[], n):
    sort denominations in descending order
    for each coin in denominations:
        while amount >= coin:
            amount -= coin
            add coin to result
    return result
