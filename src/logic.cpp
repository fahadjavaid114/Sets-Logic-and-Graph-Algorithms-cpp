/*
This program compares two logical expressions using a truth table.
It accepts input in infix notation, converts it to postfix,
evaluates the expressions for all truth values of variables,
and checks if they are logically equivalent.
*/

#include <iostream>
#include <cmath>
#include <string>
#include <cctype>
#include <limits>
#include <stdexcept>
#include <vector>
#include <algorithm>
using namespace std;

// Determines the precedence of operators
int precedence(char op)
{
    if (op == '!') return 4;
    if (op == '&') return 3;
    if (op == '|') return 2;
    if (op == '>') // Implies operator
        return 1;
    if (op == '^') // Biconditional operator
        return 0;
    return -1; // Invalid operator
}

// Checks if a character is a valid operator
bool isOperator(char c)
{
    return c == '!' || c == '&' || c == '|' || c == '>' || c == '^';
}

// Converts an infix logical expression to postfix
string infixToPostfix(const string& str, const string& variables)
{
    vector<char> stack;
    string postfix;
    bool needOperand = true;
    for (char c : str)
    {
        if (isspace(static_cast<unsigned char>(c))) continue;
        if (c == '0' || c == '1' || isalpha(static_cast<unsigned char>(c)))
        {
            if (!needOperand) throw runtime_error("Missing operator.");
            if (c != '0' && c != '1' && variables.find(c) == string::npos)
                throw runtime_error("Undeclared variable.");
            postfix += c;
            needOperand = false;
        }
        else if (c == '(')
        {
            if (!needOperand) throw runtime_error("Missing operator before parenthesis.");
            stack.push_back(c);
        }
        else if (c == ')')
        {
            if (needOperand) throw runtime_error("Missing operand before closing parenthesis.");
            while (!stack.empty() && stack.back() != '(')
            { postfix += stack.back(); stack.pop_back(); }
            if (stack.empty()) throw runtime_error("Unmatched closing parenthesis.");
            stack.pop_back();
        }
        else if (isOperator(c))
        {
            if (c == '!' && !needOperand) throw runtime_error("NOT must precede an operand.");
            if (c != '!' && needOperand) throw runtime_error("Missing operand.");
            const bool rightAssociative = c == '!' || c == '>';
            while (!stack.empty() && stack.back() != '(' &&
                   (precedence(stack.back()) > precedence(c) ||
                    (!rightAssociative && precedence(stack.back()) == precedence(c))))
            { postfix += stack.back(); stack.pop_back(); }
            stack.push_back(c);
            needOperand = true;
        }
        else throw runtime_error("Unsupported expression character.");
    }
    if (needOperand) throw runtime_error("Expression ends without an operand.");
    while (!stack.empty())
    {
        if (stack.back() == '(') throw runtime_error("Unmatched opening parenthesis.");
        postfix += stack.back(); stack.pop_back();
    }
    return postfix;
}

// Generates the truth table for the variables
void generateTruthTable(int variables, int truthTable[][10])
{
    int rows = 1 << variables; // Number of rows in the table
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < variables; j++)
        {
            // Calculate truth values for each variable
            truthTable[i][j] = (i >> (variables - j - 1)) & 1;
        }
    }
}

// Replaces variables in the expression with their truth values
string replaceVariables(string str, int values[], char variables[], int variableCount)
{
    for (int i = 0; i < variableCount; i++)
    {
        for (size_t j = 0; j < str.size(); j++)
        {
            if (str[j] == variables[i]) // Replace variable with corresponding truth value
            {
                str[j] = values[i] + '0';
            }
        }
    }
    return str;
}

// Evaluates a postfix logical expression
int evaluatePostfix(string expr)
{
    vector<int> stack;
    for (char c : expr)
    {
        if (c == '0' || c == '1') stack.push_back(c - '0');
        else if (c == '!')
        {
            if (stack.empty()) throw runtime_error("Missing unary operand.");
            stack.back() = !stack.back();
        }
        else
        {
            if (stack.size() < 2) throw runtime_error("Missing binary operand.");
            const int b = stack.back(); stack.pop_back();
            const int a = stack.back(); stack.pop_back();
            if (c == '&') stack.push_back(a && b);
            else if (c == '|') stack.push_back(a || b);
            else if (c == '>') stack.push_back(!a || b);
            else if (c == '^') stack.push_back(a == b);
            else throw runtime_error("Invalid postfix operator.");
        }
    }
    if (stack.size() != 1) throw runtime_error("Incomplete expression.");
    return stack.back();
}

int main() try
{
    int numVar, rows;
    char varArr[10];
    string expr1, expr2;

    // Instructions for input syntax
    cout << "Instructions : \n\tuse ! for NOT\n";
    cout << "\tuse & for AND\n";
    cout << "\tuse | for OR\n";
    cout << "\tuse > for Implies\n";
    cout << "\tuse ^ for Biconditional\n";
    cout << "\tuse only () parenthesis\n";

    // Input the number of variables
    cout << "\nEnter number of variables: ";
    if (!(cin >> numVar) || numVar < 0 || numVar > 10) throw runtime_error("Choose 0 to 10 variables.");

    // Input variable names
    cout << "Enter variables separated by spaces (e.g. a b c):\n";
    for (int i = 0; i < numVar; i++)
    {
        if (!(cin >> varArr[i]) || !isalpha(static_cast<unsigned char>(varArr[i])) ||
            find(varArr, varArr + i, varArr[i]) != varArr + i)
            throw runtime_error("Variable names must be distinct single letters.");
    }

    rows = 1 << numVar; // Calculate rows for the truth table

    // Input the two logical expressions
    cout << "Enter 1st Expression: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    if (!getline(cin, expr1) || expr1.size() > 4096) throw runtime_error("Expression missing or too long.");
    cout << "Enter 2nd Expression: ";
    if (!getline(cin, expr2) || expr2.size() > 4096) throw runtime_error("Expression missing or too long.");

    // Convert expressions to postfix notation
    const string declared(varArr, varArr + numVar);
    expr1 = infixToPostfix(expr1, declared);
    expr2 = infixToPostfix(expr2, declared);

    int truthTable[1024][10];
    generateTruthTable(numVar, truthTable); // Generate truth table

    // Display table header
    for (int i = 0; i < numVar; i++)
    {
        cout << varArr[i] << " | ";
    }
    cout << "Expression1 | Expression2 |\n";

    bool equivalent = true; // Check if expressions are equivalent

    // Evaluate expressions for each row of the truth table
    for (int i = 0; i < rows; i++)
    {
        string expr1Replaced = replaceVariables(expr1, truthTable[i], varArr, numVar);
        string expr2Replaced = replaceVariables(expr2, truthTable[i], varArr, numVar);

        int result1 = evaluatePostfix(expr1Replaced);
        int result2 = evaluatePostfix(expr2Replaced);

        // Display the row in the table
        for (int j = 0; j < numVar; j++)
        {
            cout << truthTable[i][j] << " | ";
        }
        cout << result1 << "           | " << result2 << "           |\n";

        // Check equivalence of results
        if (result1 != result2)
        {
            equivalent = false;
        }
    }

    // Output equivalence result
    if (equivalent)
    {
        cout << "Yes, Expressions are logically equivalent." << endl;
    }
    else
    {
        cout << "No, Expressions are NOT logically equivalent." << endl;
    }

    return 0;
}
catch (const runtime_error& e)
{
    cerr << "Input error: " << e.what() << endl;
    return 1;
}
