//// This program provides operations on two sets (A and B) such as union, intersection, and difference, 
//// and evaluates properties of relations such as reflexivity, symmetry, and antisymmetry. 
//// It uses user input to create sets and relations, then processes and displays results based on user choices.
//
//#include <iostream>
//#include <cmath>
//using namespace std;
//
//// Function to create a set by taking input from the user
//void createSet(int set[], int& size)
//{
//    for (int i = 0; i < size; i++)
//    {
//        cin >> set[i]; // Reading each element of the set
//    }
//}
//
//// Function to display a set in a formatted way
//void printSet(int set[], int size)
//{
//    cout << "{ ";
//    for (int i = 0; i < size; i++)
//    {
//        cout << set[i] << " "; // Printing each element
//    }
//    cout << "}\n";
//}
//
//// Function to calculate the union of two sets
//int Union(int a[], int sizeA, int b[], int sizeB, int result[])
//{
//    int index = 0;
//    // Add all elements of set A to the result
//    for (int i = 0; i < sizeA; i++)
//    {
//        result[index++] = a[i];
//    }
//    // Add elements of set B not already in set A
//    for (int i = 0; i < sizeB; i++)
//    {
//        bool found = false;
//        for (int j = 0; j < sizeA; j++)
//        {
//            if (b[i] == a[j])
//            {
//                found = true;
//                break;
//            }
//        }
//        if (!found)
//        {
//            result[index++] = b[i];
//        }
//    }
//    return index; // Return size of the resulting set
//}
//
//// Function to calculate the intersection of two sets
//int Intersection(int a[], int sizeA, int b[], int sizeB, int result[])
//{
//    int index = 0;
//    // Find common elements between set A and set B
//    for (int i = 0; i < sizeA; i++)
//    {
//        for (int j = 0; j < sizeB; j++)
//        {
//            if (a[i] == b[j])
//            {
//                result[index++] = a[i];
//                break; // Avoid duplicates in the result
//            }
//        }
//    }
//    return index; // Return size of the resulting set
//}
//
//// Function to calculate the difference A - B or B - A
//int Difference(int a[], int sizeA, int b[], int sizeB, int result[])
//{
//    int index = 0;
//    // Add elements of set A not in set B
//    for (int i = 0; i < sizeA; i++)
//    {
//        bool found = false;
//        for (int j = 0; j < sizeB; j++)
//        {
//            if (a[i] == b[j])
//            {
//                found = true;
//                break;
//            }
//        }
//        if (!found)
//        {
//            result[index++] = a[i];
//        }
//    }
//    return index; // Return size of the resulting set
//}
//
//// Function to calculate the maximum number of relations between two sets
//int maxRelations(int sizeA, int sizeB)
//{
//    return pow(2, sizeA * sizeB); // 2^(sizeA * sizeB)
//}
//
//// Function to check if a relation is reflexive
//bool isReflexive(int pairs[][2], int numPairs)
//{
//    for (int i = 0; i < numPairs; i++)
//    {
//        int element = pairs[i][0];
//        bool found = false;
//
//        // Check if (element, element) exists
//        for (int j = 0; j < numPairs; j++)
//        {
//            if (pairs[j][0] == element && pairs[j][1] == element)
//            {
//                found = true;
//                break;
//            }
//        }
//        if (!found)
//        {
//            return false; // Reflexive pair not found
//        }
//    }
//    return true;
//}
//
//// Function to check if a relation is symmetric
//bool isSymmetric(int pairs[][2], int numPairs)
//{
//    for (int i = 0; i < numPairs; i++)
//    {
//        bool found = false;
//        // Check if (b, a) exists for (a, b)
//        for (int j = 0; j < numPairs; j++)
//        {
//            if (pairs[i][0] == pairs[j][1] && pairs[i][1] == pairs[j][0])
//            {
//                found = true;
//                break;
//            }
//        }
//        if (!found)
//        {
//            return false; // Symmetric pair not found
//        }
//    }
//    return true;
//}
//
//// Function to check if a relation is antisymmetric
//bool isAntisymmetric(int pairs[][2], int numPairs)
//{
//    for (int i = 0; i < numPairs; i++)
//    {
//        if (pairs[i][0] != pairs[i][1]) // Ignore reflexive pairs
//        {
//            for (int j = 0; j < numPairs; j++)
//            {
//                // Check if (b, a) exists for (a, b)
//                if (pairs[i][0] == pairs[j][1] && pairs[i][1] == pairs[j][0])
//                {
//                    return false; // Antisymmetric property violated
//                }
//            }
//        }
//    }
//    return true;
//}
//
//int main()
//{
//    // Variable declarations for sets, relations, and user choices
//    int setA[100], setB[100], sizeA, sizeB, uSet[200], iSet[100], dSet[100], pairs[100][2], numPairs, choice;
//
//    while (true)
//    {
//        // Display the menu
//        cout << "\tChoose one option\n";
//        cout << "\t\t(1)  Create Sets.\n\t\t(2)  Print Sets.\n\t\t(3)  A union B.\n\t\t(4)  A intersection B.\n";
//        cout << "\t\t(5)  A - B.\n\t\t(6)  B - A.\n\t\t(7)  Maximum no. of relations.\n\t\t(8)  Reflexive Relation.\n";
//        cout << "\t\t(9)  Symmetric Relation.\n\t\t(10) Anti-Symmetric Relation.\n\t\t(11) Exit.\n";
//        cin >> choice;
//
//        // Handle user choices
//        if (choice == 1)
//        {
//            cout << "Enter no. of elements in Set A:  ";
//            cin >> sizeA;
//            cout << "Enter elements of Set A:\n";
//            createSet(setA, sizeA);
//
//            cout << "Enter no. of elements in Set B:  ";
//            cin >> sizeB;
//            cout << "Enter elements of Set B: \n";
//            createSet(setB, sizeB);
//        }
//        else if (choice == 2)
//        {
//            cout << "Set A:\n";
//            printSet(setA, sizeA);
//            cout << "Set B:\n";
//            printSet(setB, sizeB);
//        }
//        else if (choice == 3)
//        {
//            int uSize = Union(setA, sizeA, setB, sizeB, uSet);
//            cout << "A union B:\n";
//            printSet(uSet, uSize);
//        }
//        else if (choice == 4)
//        {
//            int iSize = Intersection(setA, sizeA, setB, sizeB, iSet);
//            cout << "A intersection B:\n";
//            printSet(iSet, iSize);
//        }
//        else if (choice == 5)
//        {
//            int difSize = Difference(setA, sizeA, setB, sizeB, dSet);
//            cout << "Difference A - B: ";
//            printSet(dSet, difSize);
//        }
//        else if (choice == 6)
//        {
//            int difSize = Difference(setB, sizeB, setA, sizeA, dSet);
//            cout << "Difference B - A: ";
//            printSet(dSet, difSize);
//        }
//        else if (choice == 7)
//        {
//            int max = maxRelations(sizeA, sizeB);
//            cout << "Max number of relations: " << max << endl;
//        }
//        else if (choice == 8)
//        {
//            cout << "Enter no. of pairs in relations: ";
//            cin >> numPairs;
//            cout << "Enter entries as pairs i.e. (7,6):\n";
//            for (int i = 0; i < numPairs; i++)
//            {
//                cin >> pairs[i][0] >> pairs[i][1];
//            }
//            if (isReflexive(pairs, numPairs))
//            {
//                cout << "Yes, relation is reflexive.\n";
//            }
//            else
//            {
//                cout << "NO, relation is not reflexive.\n";
//            }
//        }
//        else if (choice == 9)
//        {
//            cout << "Enter no. of pairs in relations: ";
//            cin >> numPairs;
//            cout << "Enter entries as pairs i.e. (7,8):\n";
//            for (int i = 0; i < numPairs; i++)
//            {
//                cin >> pairs[i][0] >> pairs[i][1];
//            }
//            if (isSymmetric(pairs, numPairs))
//            {
//                cout << "Yes, relation is symmetric.\n";
//            }
//            else
//            {
//                cout << "No, relation is not symmetric.\n";
//            }
//        }
//        else if (choice == 10)
//        {
//            cout << "Enter no. of pairs in relation: ";
//            cin >> numPairs;
//            cout << "Enter entries as pairs i.e. (7,6):\n";
//            for (int i = 0; i < numPairs; i++)
//            {
//                cin >> pairs[i][0] >> pairs[i][1];
//            }
//            if (isAntisymmetric(pairs, numPairs))
//            {
//                cout << "Yes, relation is antisymmetric.\n";
//            }
//            else
//            {
//                cout << "No, relation is not antisymmetric.\n";
//            }
//        }
//        else if (choice == 11)
//        {
//            break; // Exit the loop
//        }
//        cout << endl << endl;
//    }
//    return 0;
//}
