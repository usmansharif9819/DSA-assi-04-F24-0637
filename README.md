# Data Structures and Algorithms — Assignment 4

## Student Information

- **Student Name:** Usman Sharif
- **Roll Number:** F24-0637
- **Section:** C
- **Course:** Data Structures and Algorithms
- **Assignment:** 4 — Implementation of Hashing, Trees and Graph Algorithms
- **University:** University of Haripur

## Project Overview

This project demonstrates the implementation of fundamental data structures and algorithms using C++. It uses a University/City Information and Navigation System scenario based on locations in Haripur.

## Assignment Parts

1. **Hashing and Collision Handling**
   - Hash table using separate chaining.
   - Hash table using linear probing.

2. **Binary Search Tree (BST)**
   - Insertion and searching.
   - Inorder, preorder and postorder traversals.
   - Finding minimum, maximum and tree height.
   - Deletion of a node.

3. **Graph Representation, BFS and DFS**
   - Manually implemented adjacency list.
   - Weighted, undirected graph.
   - Breadth-First Search (BFS) and Depth-First Search (DFS).

4. **Dijkstra's Shortest Path**
   - Shortest-path calculation on the weighted graph.
   - Custom array-based binary min-heap.
   - Displays the shortest distance and path.

5. **Topological Sorting and Cycle Detection**
   - Kahn's topological sorting algorithm.
   - Indegree calculation and an array-based queue.
   - Cycle detection by checking whether all vertices can be processed.

## Source Code

The `Source_Code/` folder contains the five C++ source files:

- `Part1_Hashing_Chaining_LinearProbing.cpp`
- `Part2_BinarySearchTree.cpp`
- `Part3_Graph_BFS_DFS.cpp`
- `Part4_Dijkstra_OwnMinHeap.cpp`
- `Part5_TopologicalSort_CycleDetection.cpp`

## Requirements

- A C++ compiler such as **g++**.
- C++11 or later.
- Windows PowerShell, VS Code terminal, or another command-line terminal.

## How to Compile and Run

Open a terminal in the `Source_Code` folder. Compile and run each file separately.

Example for Part 1:

```bash
g++ -std=c++11 -Wall -Wextra Part1_Hashing_Chaining_LinearProbing.cpp -o part1
./part1
```

For Windows PowerShell, run the compiled program with:

```powershell
.\part1.exe
```

Repeat the same process for the other source files, changing the filename and output executable name.

## Personalized Parameters

The assignment uses the last two digits of the roll number:

- `RR = 37`
- Hash table size: `m = 11 + (37 mod 5) = 13`
- Hash function: `h(key) = (ASCII sum of key + 37) mod 13`
- Graph starting vertex: `37 mod 7 = 2`
- Graph destination vertex: `(37 + 3) mod 7 = 5`

## Repository Contents

- `Source_Code/` — all five C++ implementations.
- `Screenshots/` — original program-output and Google Maps evidence screenshots.
- `Report/` — final assignment report in PDF format.
- `README.md` — project overview and instructions.

## Evidence and Submission Notes

- Add genuine screenshots showing the program outputs for all five parts.
- Add at least three original full-screen Google Maps screenshots showing the selected origin, destination, driving route and distance in kilometres.
- Include the required BST diagram in the report/evidence.
- Verify all measured road distances against Google Maps; do not use guessed distances.
- Upload the completed final report as a PDF in the `Report/` folder.

## Conclusion

This assignment provides practical experience with hashing, binary search trees, graph traversal, shortest-path algorithms, topological sorting and cycle detection in C++.
