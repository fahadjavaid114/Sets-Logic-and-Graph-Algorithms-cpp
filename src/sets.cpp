// This program provides operations on two sets (A and B) such as union, intersection, and difference, 
// and evaluates properties of relations such as reflexivity, symmetry, and antisymmetry. 
// It uses user input to create sets and relations, then processes and displays results based on user choices.

#include <iostream>
#include <cmath>
#include <stdexcept>
#include <algorithm>
#include <string>
using namespace std;

struct EndOfInput {};

int readInt()
{
    int value;
    if (!(cin >> value))
    {
        if (cin.eof() && !cin.bad()) throw EndOfInput{};
        throw runtime_error("Expected an integer.");
    }
    return value;
}
int readSize()
{
    const int value = readInt();
    if (value < 0 || value > 100) throw runtime_error("Size must be between 0 and 100.");
    return value;
}


// Function to create a set by taking input from the user
void createSet(int set[], int& size)
{
    int uniqueSize = 0;
    for (int i = 0; i < size; ++i)
    {
        const int value = readInt();
        if (find(set, set + uniqueSize, value) == set + uniqueSize)
            set[uniqueSize++] = value;
    }
    size = uniqueSize;
}

// Function to display a set in a formatted way
void printSet(int set[], int size)
{
    cout << "{ ";
    for (int i = 0; i < size; i++)
    {
        cout << set[i] << " "; // Printing each element
    }
    cout << "}\n";
}

// Function to calculate the union of two sets
int Union(int a[], int sizeA, int b[], int sizeB, int result[])
{
    int index = 0;
    // Add all elements of set A to the result
    for (int i = 0; i < sizeA; i++)
    {
        result[index++] = a[i];
    }
    // Add elements of set B not already in set A
    for (int i = 0; i < sizeB; i++)
    {
        bool found = false;
        for (int j = 0; j < sizeA; j++)
        {
            if (b[i] == a[j])
            {
                found = true;
                break;
            }
        }
        if (!found)
        {
            result[index++] = b[i];
        }
    }
    return index; // Return size of the resulting set
}

// Function to calculate the intersection of two sets
int Intersection(int a[], int sizeA, int b[], int sizeB, int result[])
{
    int index = 0;
    // Find common elements between set A and set B
    for (int i = 0; i < sizeA; i++)
    {
        for (int j = 0; j < sizeB; j++)
        {
            if (a[i] == b[j])
            {
                result[index++] = a[i];
                break; // Avoid duplicates in the result
            }
        }
    }
    return index; // Return size of the resulting set
}

// Function to calculate the difference A - B or B - A
int Difference(int a[], int sizeA, int b[], int sizeB, int result[])
{
    int index = 0;
    // Add elements of set A not in set B
    for (int i = 0; i < sizeA; i++)
    {
        bool found = false;
        for (int j = 0; j < sizeB; j++)
        {
            if (a[i] == b[j])
            {
                found = true;
                break;
            }
        }
        if (!found)
        {
            result[index++] = a[i];
        }
    }
    return index; // Return size of the resulting set
}

// Function to calculate the maximum number of relations between two sets
string maxRelations(int sizeA, int sizeB)
{
    // Decimal doubling calculates 2^(|A|*|B|) without fixed-width overflow.
    string value = "1";
    for (int bit = 0; bit < sizeA * sizeB; ++bit)
    {
        int carry = 0;
        for (auto digit = value.rbegin(); digit != value.rend(); ++digit)
        {
            int next = (*digit - '0') * 2 + carry;
            *digit = static_cast<char>('0' + next % 10);
            carry = next / 10;
        }
        if (carry) value.insert(value.begin(), '1');
    }
    return value;
}

// Function to check if a relation is reflexive
bool isReflexive(int pairs[][2], int numPairs)
{
    // Without a separately supplied carrier set, use all observed endpoints.
    for (int i = 0; i < numPairs; ++i)
        for (int endpoint = 0; endpoint < 2; ++endpoint)
        {
            int element = pairs[i][endpoint];
            bool found = false;
            for (int j = 0; j < numPairs; ++j)
                if (pairs[j][0] == element && pairs[j][1] == element) { found = true; break; }
            if (!found) return false;
        }
    return true;
}

// Function to check if a relation is symmetric
bool isSymmetric(int pairs[][2], int numPairs)
{
    for (int i = 0; i < numPairs; i++)
    {
        bool found = false;
        // Check if (b, a) exists for (a, b)
        for (int j = 0; j < numPairs; j++)
        {
            if (pairs[i][0] == pairs[j][1] && pairs[i][1] == pairs[j][0])
            {
                found = true;
                break;
            }
        }
        if (!found)
        {
            return false; // Symmetric pair not found
        }
    }
    return true;
}

// Function to check if a relation is antisymmetric
bool isAntisymmetric(int pairs[][2], int numPairs)
{
    for (int i = 0; i < numPairs; i++)
    {
        if (pairs[i][0] != pairs[i][1]) // Ignore reflexive pairs
        {
            for (int j = 0; j < numPairs; j++)
            {
                // Check if (b, a) exists for (a, b)
                if (pairs[i][0] == pairs[j][1] && pairs[i][1] == pairs[j][0])
                {
                    return false; // Antisymmetric property violated
                }
            }
        }
    }
    return true;
}

int main() try
{
    // Variable declarations for sets, relations, and user choices
    int setA[100], setB[100], sizeA = 0, sizeB = 0, uSet[200], iSet[100], dSet[100], pairs[100][2], numPairs = 0, choice;

    while (true)
    {
        // Display the menu
        cout << "\tChoose one option\n";
        cout << "\t\t(1)  Create Sets.\n\t\t(2)  Print Sets.\n\t\t(3)  A union B.\n\t\t(4)  A intersection B.\n";
        cout << "\t\t(5)  A - B.\n\t\t(6)  B - A.\n\t\t(7)  Maximum no. of relations.\n\t\t(8)  Reflexive Relation.\n";
        cout << "\t\t(9)  Symmetric Relation.\n\t\t(10) Anti-Symmetric Relation.\n\t\t(11) Exit.\n";
        choice = readInt();

        // Handle user choices
        if (choice == 1)
        {
            cout << "Enter no. of elements in Set A:  ";
            sizeA = readSize();
            cout << "Enter elements of Set A:\n";
            createSet(setA, sizeA);

            cout << "Enter no. of elements in Set B:  ";
            sizeB = readSize();
            cout << "Enter elements of Set B: \n";
            createSet(setB, sizeB);
        }
        else if (choice == 2)
        {
            cout << "Set A:\n";
            printSet(setA, sizeA);
            cout << "Set B:\n";
            printSet(setB, sizeB);
        }
        else if (choice == 3)
        {
            int uSize = Union(setA, sizeA, setB, sizeB, uSet);
            cout << "A union B:\n";
            printSet(uSet, uSize);
        }
        else if (choice == 4)
        {
            int iSize = Intersection(setA, sizeA, setB, sizeB, iSet);
            cout << "A intersection B:\n";
            printSet(iSet, iSize);
        }
        else if (choice == 5)
        {
            int difSize = Difference(setA, sizeA, setB, sizeB, dSet);
            cout << "Difference A - B: ";
            printSet(dSet, difSize);
        }
        else if (choice == 6)
        {
            int difSize = Difference(setB, sizeB, setA, sizeA, dSet);
            cout << "Difference B - A: ";
            printSet(dSet, difSize);
        }
        else if (choice == 7)
        {
            string max = maxRelations(sizeA, sizeB);
            cout << "Max number of relations: " << max << endl;
        }
        else if (choice == 8)
        {
            cout << "Enter no. of pairs in relations: ";
            numPairs = readSize();
            cout << "Enter each pair as two space-separated integers, e.g. 7 6:\n";
            for (int i = 0; i < numPairs; i++)
            {
                pairs[i][0] = readInt();
                pairs[i][1] = readInt();
            }
            if (isReflexive(pairs, numPairs))
            {
                cout << "Yes, relation is reflexive.\n";
            }
            else
            {
                cout << "NO, relation is not reflexive.\n";
            }
        }
        else if (choice == 9)
        {
            cout << "Enter no. of pairs in relations: ";
            numPairs = readSize();
            cout << "Enter each pair as two space-separated integers, e.g. 7 8:\n";
            for (int i = 0; i < numPairs; i++)
            {
                pairs[i][0] = readInt();
                pairs[i][1] = readInt();
            }
            if (isSymmetric(pairs, numPairs))
            {
                cout << "Yes, relation is symmetric.\n";
            }
            else
            {
                cout << "No, relation is not symmetric.\n";
            }
        }
        else if (choice == 10)
        {
            cout << "Enter no. of pairs in relation: ";
            numPairs = readSize();
            cout << "Enter each pair as two space-separated integers, e.g. 7 6:\n";
            for (int i = 0; i < numPairs; i++)
            {
                pairs[i][0] = readInt();
                pairs[i][1] = readInt();
            }
            if (isAntisymmetric(pairs, numPairs))
            {
                cout << "Yes, relation is antisymmetric.\n";
            }
            else
            {
                cout << "No, relation is not antisymmetric.\n";
            }
        }
        else if (choice == 11)
        {
            break; // Exit the loop
        }
        cout << endl << endl;
    }
    return 0;
}
catch (const EndOfInput&)
{
    return 0;
}
catch (const runtime_error& e)
{
    cerr << e.what() << endl;
    return 1;
}
