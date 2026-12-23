"""Regression tests through all three original console entry points."""
from pathlib import Path
import subprocess
import sys

root = Path(sys.argv[1]).resolve()

def run(tool, data, markers, expected=0):
    p = subprocess.run([str(root / tool)], input=data, capture_output=True, text=True, timeout=10)
    assert p.returncode == expected, (tool, p.returncode, p.stderr, p.stdout)
    output = p.stdout + p.stderr
    for mark in markers:
        assert mark in output, (tool, mark, output)
    return output

run("sets", "2\n11\n", ["Set A:\n{ }", "Set B:\n{ }"])
run("sets", "1\n4\n1 1 2 3\n3\n2 4 4\n3\n4\n5\n6\n7\n11\n", [
    "A union B:\n{ 1 2 3 4 }", "A intersection B:\n{ 2 }", "Difference A - B: { 1 3 }",
    "Difference B - A: { 4 }", "Max number of relations: 64"])
run("sets", "1\n8\n1 2 3 4 5 6 7 8\n8\n1 2 3 4 5 6 7 8\n7\n11\n",
    ["Max number of relations: 18446744073709551616"])
run("sets", "8\n2\n1 1\n1 2\n8\n3\n1 1\n2 2\n1 2\n9\n2\n1 2\n2 1\n10\n2\n1 2\n2 1\n11\n",
    ["NO, relation is not reflexive.", "Yes, relation is reflexive.", "Yes, relation is symmetric.", "No, relation is not antisymmetric."])
run("sets", "1\n101", ["Size must be between 0 and 100."], 1)

run("logic", "2\na b\n!(a & b)\n!a | !b\n", ["Yes, Expressions are logically equivalent."])
run("logic", "2\na b\na&b\na|b\n", ["No, Expressions are NOT logically equivalent."])
run("logic", "3\na b c\na|b&c\na|(b&c)\n", ["Yes, Expressions are logically equivalent."])
run("logic", "3\na b c\na>b>c\na>(b>c)\n", ["Yes, Expressions are logically equivalent."])
run("logic", "1\na\n!!a\na\n", ["Yes, Expressions are logically equivalent."])
run("logic", "0\n1\n!0\n", ["Yes, Expressions are logically equivalent."])
run("logic", "1\na\n(a\na\n", ["Unmatched opening parenthesis."], 1)
run("logic", "1\na\nb\na\n", ["Undeclared variable."], 1)
run("logic", "1\na\na&\na\n", ["Expression ends without an operand."], 1)
run("logic", "2\na a\na\na\n", ["Variable names must be distinct single letters."], 1)
run("logic", "11\n", ["Choose 0 to 10 variables."], 1)

run("mst", "4\n0 1 4 0\n1 0 2 5\n4 2 0 3\n0 5 3 0\n", [
    "Minimum cost using Kruskal's: 6", "Minimum cost using Prim's: 6"])
run("mst", "3\n0 -2 5\n-2 0 -1\n5 -1 0\n", [
    "Minimum cost using Kruskal's: -3", "Minimum cost using Prim's: -3"])
run("mst", "3\n0 2147483647 0\n2147483647 0 2147483647\n0 2147483647 0\n", [
    "Minimum cost using Kruskal's: 4294967294", "Minimum cost using Prim's: 4294967294"])
run("mst", "3\n0 2 0\n2 0 0\n0 0 0\n", ["Kruskal: no spanning tree", "Prim: no spanning tree"])
run("mst", "1\n0\n", ["Minimum cost using Kruskal's: 0", "Minimum cost using Prim's: 0"])
run("mst", "2\n0 1\n2 0\n", ["Matrix must be symmetric with a zero diagonal."], 1)
run("mst", "0\n", ["Vertex count must be between 1 and 100."], 1)
print("All discrete mathematics CLI cases passed.")
