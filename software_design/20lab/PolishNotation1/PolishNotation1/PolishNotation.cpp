#include <iostream>
#include <stack>
#include <algorithm>
#include <cctype>
#include <string>

using namespace std;

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

int precedence(char c) {
    if (c == '+' || c == '-')
        return 1;
    if (c == '*' || c == '/')
        return 2;
    return 0;
}

string infixToPrefix(const string& infix) {
    stack<char> operators; 
    stack<string> operands;

    for (int i = 0; i < infix.length(); ++i) {
        char c = infix[i];

        if (isspace(c)) {
            continue; 
        }
        else if (isalnum(c)) {
            operands.push(string(1, c));
        }
        else if (c == '(') {
            operators.push(c); 
        }
        else if (c == ')') {
            // Обработка закрывающей скобки
            while (!operators.empty() && operators.top() != '(') {
                string op2 = operands.top(); operands.pop();
                string op1 = operands.top(); operands.pop();
                char op = operators.top(); operators.pop();
                operands.push(op + op1 + op2); // Формируем подвыражение
            }
            operators.pop(); 
        }
        else if (isOperator(c)) {
            // Обработка оператора
            while (!operators.empty() && precedence(operators.top()) >= precedence(c)) {
                string op2 = operands.top(); operands.pop();
                string op1 = operands.top(); operands.pop();
                char op = operators.top(); operators.pop();
                operands.push(op + op1 + op2); // Формируем подвыражение
            }
            operators.push(c); 
        }
    }

    // Обработка оставшихся операторов в стеке
    while (!operators.empty()) {
        string op2 = operands.top(); operands.pop();
        string op1 = operands.top(); operands.pop();
        char op = operators.top(); operators.pop();
        operands.push(op + op1 + op2);
    }

    return operands.top(); 
}

int main() {
    setlocale(LC_ALL, "rus");
    string infix;
    cout << "Введите инфиксное выражение: ";
    std::getline(cin, infix);

    string prefix = infixToPrefix(infix);
    cout << "Префиксная нотация: " << prefix << endl;

    return 0;
}
