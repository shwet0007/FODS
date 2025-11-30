#include <iostream>
#include <stack>
#include <string>
#include <cctype>
#include <sstream>
#include <algorithm>
using namespace std;

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/' || op == '%') return 2;
    return 0;
}

int applyOp(int a, int b, char op) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': 
            if (b == 0) throw runtime_error("Division by zero");
            return a / b;
        case '%': 
            if (b == 0) throw runtime_error("Modulo by zero");
            return a % b;
    }
    return 0;
}

string infixToPostfix(string infix) {
    stack<char> st;
    string output;
    for (int i = 0; i < infix.length(); i++) {
        if (isspace(infix[i])) continue;

        if (isdigit(infix[i])) { 
            // multi-digit handling
            while (i < infix.length() && isdigit(infix[i])) {
                output += infix[i];
                i++;
            }
            output += ' ';
            i--;
        }
        else if (infix[i] == '(') st.push('(');
        else if (infix[i] == ')') {
            while (!st.empty() && st.top() != '(') {
                output += st.top(); output += ' '; st.pop();
            }
            if (!st.empty()) st.pop();
        }
        else { // operator
            while (!st.empty() && precedence(st.top()) >= precedence(infix[i])) {
                output += st.top(); output += ' '; st.pop();
            }
            st.push(infix[i]);
        }
    }
    while (!st.empty()) {
        output += st.top(); output += ' '; st.pop();
    }
    return output;
}

int evaluatePostfix(string postfix) {
    stack<int> st;
    stringstream ss(postfix);
    string token;
    while (ss >> token) {
        if (isdigit(token[0])) {
            st.push(stoi(token));
        } else {
            if (st.size() < 2) throw runtime_error("Invalid expression");
            int b = st.top(); st.pop();
            int a = st.top(); st.pop();
            st.push(applyOp(a, b, token[0]));
        }
    }
    if (st.size() != 1) throw runtime_error("Invalid expression");
    return st.top();
}

string infixToPrefix(string infix) {
    reverse(infix.begin(), infix.end());
    for (int i = 0; i < infix.length(); i++) {
        if (infix[i] == '(') infix[i] = ')';
        else if (infix[i] == ')') infix[i] = '(';
    }
    string postfix = infixToPostfix(infix);
    stringstream ss(postfix);
    string token, prefix;
    while (ss >> token) prefix = token + " " + prefix;
    return prefix;
}

int main() {
    string infix;
    cout << "Enter an infix expression: ";
    getline(cin, infix);
    try {
        string postfix = infixToPostfix(infix);
        string prefix = infixToPrefix(infix);
        int result = evaluatePostfix(postfix);

        cout << "Postfix: " << postfix << endl;
        cout << "Prefix: " << prefix << endl;
        cout << "Evaluated Result: " << result << endl;
    } 
    catch (exception &e) {
        cout << "Error: " << e.what() << endl;
    }
    return 0;
}
