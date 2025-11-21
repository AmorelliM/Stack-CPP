#include "LinkedStack.h"
#include <cctype>
#include <iostream>
#include <string>
using namespace std;

string convertToPostFix(string expression);
int precedence(char op);
bool isOperator(char token);
double evaluate(string expression);
double evaluateOperator(char op, double operand1, double operand2);

int main() {
    string expression;

    cout << "Enter an expression: ";
    getline(cin, expression);  

    string postFixExpression = convertToPostFix(expression);
    cout << "Postfix Expression: " << postFixExpression << endl;

    double result = evaluate(postFixExpression);
    cout << "Evaluated Result: " << result << endl;

    return 0; 
}

string convertToPostFix(string expression) {
    LinkedStack<char> operatorStack;
    string postFix = "";
    string number = "";  

    for (char token : expression) {
        if (isspace(token)) {
            continue;
        }
        if (isdigit(token)) {
            number += token; 
        } else {
            if (!number.empty()) {
                postFix += number + ' ';  // Add the complete number to postfix
                number = "";  // Reset for the next number
            }
            if (token == '(') {
                operatorStack.push(token);
            } else if (token == ')') {
                while (!operatorStack.isEmpty() && operatorStack.peek() != '(') {
                    postFix += operatorStack.peek();
                    postFix += ' ';
                    operatorStack.pop();
                }
                operatorStack.pop();  // Pop the '('
            } else if (isOperator(token)) {
                while (!operatorStack.isEmpty() && precedence(operatorStack.peek()) >= precedence(token)) {
                    postFix += operatorStack.peek();
                    postFix += ' ';
                    operatorStack.pop();
                }
                operatorStack.push(token);
            }
        }
    }

    // Handle the last number if there is one
    if (!number.empty()) {
        postFix += number + ' ';
    }

    while (!operatorStack.isEmpty()) {
        postFix += operatorStack.peek();
        postFix += ' ';
        operatorStack.pop();
    }

    return postFix;
}

int precedence(char op) {
    switch (op) {
        case '*':
        case '/':
            return 1; // Higher precedence
        case '+':
        case '-':
            return 0; // Lower precedence 
        default:
            return -1; // Non-operator
    }
}

bool isOperator(char token) {
    return token == '*' || token == '/' || token == '+' || token == '-';
}

double evaluate(string expression) {
    LinkedStack<double> operandStack;
    string number = "";

    for (char token : expression) {
        if (isspace(token)) {
            if (!number.empty()) {
                operandStack.push(stod(number));  // Convert string to double
                number = "";  // Reset number
            }
            continue;  // Skip spaces
        }
        if (isdigit(token)) {
            number += token;  // Build multi-digit number
        } else if (isOperator(token)) {
            if (!number.empty()) {
                operandStack.push(stod(number));
                number = "";  // Reset number
            }
            double operand2 = operandStack.pop();
            double operand1 = operandStack.pop();
            double result = evaluateOperator(token, operand1, operand2);
            operandStack.push(result);
        }
    }

    // Handle the last number if there is one
    if (!number.empty()) {
        operandStack.push(stod(number));
    }

    return operandStack.peek();
}

double evaluateOperator(char op, double operand1, double operand2) {
    switch (op) {
        case '+':
            return operand1 + operand2;
        case '-':
            return operand1 - operand2;
        case '*':
            return operand1 * operand2;
        case '/':
            if (operand2 != 0) {
                return operand1 / operand2; 
            } else {
                cout << "Division by zero!" << endl;
                return 0.0; // Handle division by zero
            }
        default:
            cout << "Invalid operator!" << endl; // Handle invalid operator
            return 0.0;
    }
}
