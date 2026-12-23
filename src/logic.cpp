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
    if (op == '!') // NOT operator
        return 3;
    if (op == '&' || op == '|') // AND, OR operators
        return 2;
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
string infixToPostfix(string str)
{
    char stack[100];
    int top = -1;
    string postfix = "";

    // Process each character in the string
    for (char c : str)
    {
        if (isalnum(c)) // If it's a variable, add to postfix
        {
            postfix += c;
        }
        else if (c == '(') // Push opening parenthesis to stack
        {
            stack[++top] = c;
        }
        else if (c == ')') // Process closing parenthesis
        {
            while (top != -1 && stack[top] != '(')
            {
                postfix += stack[top--];
            }
            if (top != -1 && stack[top] == '(')
            {
                top--; // Remove opening parenthesis
            }
        }
        else if (isOperator(c)) // Handle operators
        {
            while (top != -1 && precedence(stack[top]) >= precedence(c))
            {
                postfix += stack[top--];
            }
            stack[++top] = c;
        }
    }

    // Append remaining operators in the stack
    while (top != -1)
    {
        postfix += stack[top--];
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
    int stack[100];
    int top = -1;

    // Process each character in the postfix expression
    for (char c : expr)
    {
        if (c == '0' || c == '1') // Push truth values onto stack
        {
            stack[++top] = c - '0';
        }
        else if (c == '!') // Evaluate NOT operator
        {
            int a = stack[top--];
            stack[++top] = !a;
        }
        else // Evaluate binary operators
        {
            int b = stack[top--];
            int a = stack[top--];
            if (c == '&') stack[++top] = a & b; // AND
            else if (c == '|') stack[++top] = a | b; // OR
            else if (c == '>') stack[++top] = (!a) | b; // Implies
            else if (c == '^') stack[++top] = (a == b); // Biconditional
        }
    }

    return stack[top]; // Final result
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
    expr1 = infixToPostfix(expr1);
    expr2 = infixToPostfix(expr2);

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
