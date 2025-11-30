#include <iostream>
#include <stack>
using namespace std;

int factorialRecursive(int n, int depth = 1) {
    cout << "Recursion Depth " << depth << " : factorial(" << n << ")\n";
    if (n == 0 || n == 1) return 1;
    return n * factorialRecursive(n - 1, depth + 1);
}

int factorialStack(int n) {
    stack<int> st;
    for (int i = n; i > 1; --i) st.push(i);

    int result = 1;
    int depth = 0;
    while (!st.empty()) {
        int val = st.top();
        st.pop();
        result *= val;
        depth++;
        cout << "Stack Depth " << depth << " : multiply by " << val << "\n";
    }
    return result;
}

void towerOfHanoiRecursive(int n, char from, char to, char aux, int depth = 1) {
    cout << "Recursion Depth " << depth << " : Move " << n << " disks from " 
         << from << " to " << to << " using " << aux << endl;
    if (n == 1) {
        cout << "Move disk 1 from " << from << " to " << to << endl;
        return;
    }
    towerOfHanoiRecursive(n - 1, from, aux, to, depth + 1);
    cout << "Move disk " << n << " from " << from << " to " << to << endl;
    towerOfHanoiRecursive(n - 1, aux, to, from, depth + 1);
}

struct HanoiFrame {
    int n;
    char from, to, aux;
    int stage; 
};

void towerOfHanoiStack(int n, char from, char to, char aux) {
    stack<HanoiFrame> st;
    st.push({n, from, to, aux, 0});
    int depth = 0;

    while (!st.empty()) {
        HanoiFrame &frame = st.top();
        depth = st.size();

        if (frame.n == 1) {
            cout << "Stack Depth " << depth << " : Move disk 1 from " 
                 << frame.from << " to " << frame.to << endl;
            st.pop();
        } else if (frame.stage == 0) {
            frame.stage = 1;
            st.push({frame.n - 1, frame.from, frame.aux, frame.to, 0});
        } else {
            cout << "Stack Depth " << depth << " : Move disk " << frame.n 
                 << " from " << frame.from << " to " << frame.to << endl;
            st.pop();
            st.push({frame.n - 1, frame.aux, frame.to, frame.from, 0});
        }
    }
}

int main() {
    cout << "=== FACTORIAL ===\n";
    int n;
    cout << "Enter a number for factorial: ";
    cin >> n;

    cout << "\nRecursive factorial execution:\n";
    int recFact = factorialRecursive(n);
    cout << "Result (recursive): " << recFact << endl;

    cout << "\nStack simulation factorial execution:\n";
    int stackFact = factorialStack(n);
    cout << "Result (stack simulation): " << stackFact << endl;

    cout << "\n=== TOWER OF HANOI ===\n";
    int disks;
    cout << "Enter number of disks: ";
    cin >> disks;

    cout << "\nRecursive Tower of Hanoi execution:\n";
    towerOfHanoiRecursive(disks, 'A', 'C', 'B');

    cout << "\nStack simulation Tower of Hanoi execution:\n";
    towerOfHanoiStack(disks, 'A', 'C', 'B');

    return 0;
}
