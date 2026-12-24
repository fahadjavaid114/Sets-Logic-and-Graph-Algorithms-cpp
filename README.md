# Discrete Mathematics Toolkit — C++

**Live demo:** [https://onlinegdb.com/Q58MPp2gb](https://onlinegdb.com/Q58MPp2gb)

A collection of three standalone console tools originally developed for the Discrete Structures course by **Fahad Javaid and Abdul Rafay**. The toolkit demonstrates operations from set theory, propositional logic, and graph theory through practical C++ implementations.

## Try online

[Run the discrete mathematics toolkit on OnlineGDB](https://onlinegdb.com/Q58MPp2gb). Click Run, then select 1 for sets and relations, 2 for propositional logic, or 3 for Kruskal/Prim minimum spanning trees. The online version combines all three original programs behind a small menu, keeping their algorithms intact. Run it again to select another module.

## Modules

| Program | Features |
| --- | --- |
| **Sets and relations** | Construct two sets, union, intersection, directional differences, exact relation counts, and reflexive/symmetric/antisymmetric relation checks |
| **Propositional logic** | Convert infix expressions to postfix, generate truth tables, evaluate each row, and compare logical equivalence |
| **Minimum spanning tree** | Compute an undirected graph's MST with both Kruskal's union-find algorithm and Prim's greedy algorithm; report edges, total costs, or disconnected graphs |

All three programs are terminal-based. They are independent executables, not a web application.

## Local run setup

Clone the repository (or download its ZIP and open the extracted folder):

```sh
git clone https://github.com/fahadjavaid114/Sets-Logic-and-Graph-Algorithms-cpp.git
cd Sets-Logic-and-Graph-Algorithms-cpp
```

A C++11 or newer compiler is required. There are no external C++ library dependencies.

```sh
make
```

The build creates the following executables:

```sh
./build/sets
./build/logic
./build/mst
```

To compile directly, for example:

```sh
g++ -std=c++11 -O2 -Wall -Wextra src/sets.cpp -o sets
g++ -std=c++11 -O2 -Wall -Wextra src/logic.cpp -o logic
g++ -std=c++11 -O2 -Wall -Wextra src/mst.cpp -o mst
```

On Windows with MinGW-w64, use the same compiler commands with `-o sets.exe`, `-o logic.exe`, and `-o mst.exe` respectively, then run the executables from PowerShell. Linux compilation and tests were verified; the Windows commands were not independently compiler-tested.

## Usage examples

### 1. Sets and relations

Choose **Create Sets**, input the element counts and space-separated integer elements, then select the operation.

For A = {1, 2, 3} and B = {2, 4}:

- A ∪ B = {1, 2, 3, 4}
- A ∩ B = {2}
- A − B = {1, 3}
- B − A = {4}
- Number of possible relations from A to B = 2^(3×2) = 64

Repeated values are treated as one set member. Enter relation pairs as two space-separated integers per pair. Reflexivity is measured over all endpoints that occur in the supplied pairs, because the console does not ask for a separate carrier set. The input limit is 100 elements per set or 100 relation pairs.

### 2. Truth tables

Enter the number of variables (0–10), the distinct single-letter variable names separated by spaces, then two expressions on separate lines. You can also use constants `0` and `1`.

| Operator | Meaning |
| --- | --- |
| `!` | NOT |
| `&` | AND |
| `\|` | OR |
| `>` | Implication |
| `^` | Biconditional |

The operators are listed in descending precedence. Negation and implication associate to the right. Parentheses override precedence.

Example:

```text
2
a b
!(a & b)
!a | !b
```

The generated four-row truth table demonstrates De Morgan's law: the two expressions are equivalent. The calculator validates malformed expressions and undeclared variables.

### 3. Minimum spanning tree

Enter the vertex count (1–100), then the symmetric adjacency matrix of an undirected graph. Use `0` for no edge, including diagonal entries. Negative nonzero weights are supported; zero-weight edges cannot be represented by this input convention.

```text
4
0 1 4 0
1 0 2 5
4 2 0 3
0 5 3 0
```

Both algorithms return a minimum cost of 6. A disconnected graph has no spanning tree, which both algorithms report instead of returning a misleading partial cost.

## Tests

```sh
make test
```

The Python regression script launches all three actual executables with mathematical input examples, checking duplicate sets, exact large relation counts, relation properties, precedence and associativity, invalid logical expressions, connected and disconnected graphs, negative weights, and total costs beyond the 32-bit integer range.

## File layout and recovery

```
src/sets.cpp    Set operations and relation checks
src/logic.cpp   Truth tables and logical equivalence
src/mst.cpp     Kruskal and Prim minimum spanning trees
tests/smoke.py  End-to-end console tests
Makefile        Build/test targets
```

The first commit preserves the three original source members of the team's local submission archive. Two source files originally had their implementation line-commented; later maintenance activates them as separate programs and adds validation, safer arithmetic and expression parsing, disconnected-graph handling and regression tests. The current Git history reflects recovery and maintenance, not an invented historical coursework timeline. No private submission document or student identifiers are included.
