# Algorithms - Assignment 2

## Team Members
- ראופה אבו נסרה
- אמין עבד אלקאדר

## Project
Campus Network Planning using Prim and Dijkstra.

## Implementation
- C++17
- Adjacency lists
- Priority queue
- Minimum Spanning Tree
- Shortest Path
- Independent exhaustive path verification

## Compiler Version
G++ 15.2.0
Standard: C++17
Environment: Ubuntu, GitHub Actions

## Build Commands

g++ -std=c++17 -Wall -Wextra main.cpp Algorithms.cpp -o campus

g++ -std=c++17 -Wall -Wextra tests.cpp Algorithms.cpp -o tests

## Run Commands

./campus < testdata/sample.in

./tests

## Test Results
- doctest version: 2.4.11
- Test cases: 9 passed, 0 failed
- Assertions: 209 passed, 0 failed
- Sample output comparison: PASSED
- Overall status: SUCCESS

## Sample Results
- MST total weight: 5
- MST edges: 3
- Shortest path: A -> C -> D
- Shortest path total weight: 4

## Verification
Automated tests executed using GitHub Actions
on 27/12/2026.
