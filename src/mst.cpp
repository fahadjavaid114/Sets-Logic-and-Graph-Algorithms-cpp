/*
This program demonstrates Kruskal's and Prim's algorithms for finding the Minimum Spanning Tree (MST) of a graph.
It takes an adjacency matrix as input, computes the MST using both methods, and outputs the edges in the MST along with the total cost.
Kruskal's algorithm uses a union-find structure, while Prim's algorithm employs a greedy approach to select edges.
*/

#include <iostream>
#include <algorithm>
#include <climits>
#include <limits>
using namespace std;

const int MAX = 100; // Maximum number of vertices

// Finds the representative of the set containing 'node' using path compression
int findParent(int parent[], int node)
{
    if (parent[node] == node) // If 'node' is its own parent, return it
        return node;
    return findParent(parent, parent[node]); // Recursive call with path compression
}

// Performs union of two sets containing 'u' and 'v' based on their ranks
void unionSets(int parent[], int rank[], int u, int v)
{
    int rootU = findParent(parent, u); // Find root of set containing 'u'
    int rootV = findParent(parent, v); // Find root of set containing 'v'

    // Attach smaller rank tree under root of the larger rank tree
    if (rank[rootU] > rank[rootV])
    {
        parent[rootV] = rootU;
    }
    else if (rank[rootU] < rank[rootV])
    {
        parent[rootU] = rootV;
    }
    else
    {
        parent[rootV] = rootU; // Merge and increment rank of the new root
        rank[rootU]++;
    }
}

// Implements Kruskal's algorithm to compute the MST
void kruskalMST(int graph[MAX][MAX], int vertices)
{
    int parent[MAX], rank[MAX]; // Union-Find structures
    int mst[MAX][3]; // Stores edges in the MST
    int edges[MAX * MAX][3]; // Stores all edges in the graph
    int edgeCount = 0;

    // Initialize each vertex to be its own parent and rank to 0
    for (int i = 0; i < vertices; i++)
    {
        parent[i] = i;
        rank[i] = 0;
    }

    // Collect all edges from the adjacency matrix
    for (int i = 0; i < vertices; i++)
    {
        for (int j = i + 1; j < vertices; j++)
        {
            if (graph[i][j] != 0) // If an edge exists
            {
                edges[edgeCount][0] = i;
                edges[edgeCount][1] = j;
                edges[edgeCount][2] = graph[i][j];
                edgeCount++;
            }
        }
    }

    // Sort edges by weight using Bubble Sort
    for (int i = 0; i < edgeCount - 1; i++)
    {
        for (int j = i + 1; j < edgeCount; j++)
        {
            if (edges[i][2] > edges[j][2])
            {
                // Swap edges
                swap(edges[i], edges[j]);
            }
        }
    }

    int mstEdges = 0;
    long long totalCost = 0;

    // Process edges in sorted order
    for (int i = 0; i < edgeCount && mstEdges < vertices - 1; i++)
    {
        int u = edges[i][0]; // Start vertex of edge
        int v = edges[i][1]; // End vertex of edge
        int w = edges[i][2]; // Weight of edge

        // If including this edge doesn't form a cycle
        if (findParent(parent, u) != findParent(parent, v))
        {
            mst[mstEdges][0] = u;
            mst[mstEdges][1] = v;
            mst[mstEdges][2] = w;
            totalCost += w; // Add edge weight to total cost
            mstEdges++;
            unionSets(parent, rank, u, v); // Union the sets
        }
    }

    if (mstEdges != vertices - 1)
    {
        cout << "Kruskal: no spanning tree (graph is disconnected).\n";
        return;
    }
    // Print the MST edges and total cost
    cout << "Kruskal's MST:\n";
    for (int i = 0; i < mstEdges; i++)
    {
        cout << mst[i][0] << " - " << mst[i][1] << " Weight: " << mst[i][2] << endl;
    }
    cout << "Minimum cost using Kruskal's: " << totalCost << endl;
}

// Implements Prim's algorithm to compute the MST
void primMST(int graph[MAX][MAX], int vertices)
{
    bool inMST[MAX]; // Tracks vertices included in the MST
    int parent[MAX]; // Stores parent of each vertex in the MST
    long long key[MAX]; // Stores minimum edge weight to include a vertex
    long long totalCost = 0;

    // Initialize keys as infinity, parents as undefined, and MST inclusion as false
    for (int i = 0; i < vertices; i++)
    {
        key[i] = numeric_limits<long long>::max();
        parent[i] = -1;
        inMST[i] = false;
    }

    key[0] = 0; // Start with the first vertex

    for (int count = 0; count < vertices; count++)
    {
        long long minKey = numeric_limits<long long>::max();
        int u = -1;

        // Select the vertex with the smallest key value
        for (int v = 0; v < vertices; v++)
        {
            if (!inMST[v] && key[v] < minKey)
            {
                minKey = key[v];
                u = v;
            }
        }

        if (u == -1)
        {
            cout << "Prim: no spanning tree (graph is disconnected).\n";
            return;
        }
        inMST[u] = true; // Include the selected vertex in MST
        totalCost += key[u]; // Add its key value to total cost

        // Update keys and parents for adjacent vertices
        for (int v = 0; v < vertices; v++)
        {
            if (graph[u][v] && !inMST[v] && graph[u][v] < key[v])
            {
                key[v] = graph[u][v];
                parent[v] = u;
            }
        }
    }

    // Print the MST edges and total cost
    cout << "\nPrim's MST:\n";
    for (int i = 1; i < vertices; i++)
    {
        cout << parent[i] << " - " << i << " Weight: " << graph[i][parent[i]] << endl;
    }
    cout << "Minimum cost using Prim's: " << totalCost << endl;
}

int main()
{
    int vertices;
    int graph[MAX][MAX] = { 0 }; // Adjacency matrix representation

    // Input number of vertices
    cout << "Enter the number of vertices: ";
    if (!(cin >> vertices) || vertices < 1 || vertices > MAX) { cerr << "Vertex count must be between 1 and 100.\n"; return 1; }

    // Input the adjacency matrix
    cout << "Enter the adjacency matrix (use '0' for no edge):\n";
    for (int i = 0; i < vertices; i++)
    {
        for (int j = 0; j < vertices; j++)
        {
            if (!(cin >> graph[i][j])) { cerr << "Invalid adjacency matrix entry.\n"; return 1; }
        }
    }

    // These algorithms operate on an undirected graph with no self-loops.
    for (int i = 0; i < vertices; ++i)
        for (int j = 0; j < vertices; ++j)
            if ((i == j && graph[i][j] != 0) || graph[i][j] != graph[j][i])
            {
                cerr << "Matrix must be symmetric with a zero diagonal.\n";
                return 1;
            }

    // Execute Kruskal's and Prim's algorithms
    kruskalMST(graph, vertices);
    primMST(graph, vertices);

    return 0;
}
