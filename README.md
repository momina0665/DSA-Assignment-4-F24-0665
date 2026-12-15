Assignment 4 – University/City Information and Navigation System

Student Information

- Name: Momina Bibi
- University: University of Haripur
- Department: Information Technology
- Course: Data Structures and Algorithms (DSA)
- Assignment: Assignment 4
- Roll Number: F24-0665
1. Project Overview

The University/City Information and Navigation System is a C++ based project developed for Assignment 4 of Data Structures and Algorithms.

The purpose of this project is to demonstrate the practical implementation of different data structures and algorithms used in information management, searching, navigation, shortest-path finding, and task scheduling.

2. Personalized Parameters

The following values are calculated using roll number 65.

Parameter| Calculation| Result
Roll Number (RR)| Given| 65
Hash Table Size| 11 + (65 mod 5)| 11
Starting Vertex| 65 mod 7| 2
Destination Vertex| (65 + 3) mod 7| 5

BST Keys

Formula:

"key_i = (RR + 13 × i) mod 100"

Generated keys in insertion order:

"65, 78, 91, 4, 17, 30, 43, 56, 69, 82"

3. Implemented Data Structures and Algorithms

Part 1: Hash Table

- Hashing using ASCII sum and personalized roll number.
- Separate Chaining for collision handling.
- Linear Probing for collision handling.
- Insertion, searching, deletion, and display operations.
- Collision counting and load factor calculation.
- Ten unique place keys, including the home key.

Part 2: Binary Search Tree (BST)

- Insertion of ten personalized keys in the required order.
- Inorder traversal.
- Preorder traversal.
- Postorder traversal.
- Height calculation.
- Minimum and maximum key identification.
- Searching for key_5.
- Root deletion using the inorder successor.

Part 3: Graph Traversal

- Graph representation using an adjacency list.
- Seven real-world locations (vertices).
- Connected, undirected, weighted graph.
- At least ten road connections.
- Breadth First Search (BFS).
- Depth First Search (DFS).
- Alphabetical neighbour processing.

Part 4: Dijkstra's Shortest Path Algorithm

- Array-based Binary Min-Heap.
- Heap insertion and deletion operations.
- Lazy insertion technique.
- Shortest distance calculation.
- Predecessor array.
- Shortest path reconstruction.
- Starting vertex: 2.
- Destination vertex: 5.
- First five heap operation states.

Part 5: Topological Sorting

- Directed Acyclic Graph (DAG).
- Six tasks or courses.
- Dependency relationships.
- Kahn's Topological Sorting Algorithm.
- Array-based queue implementation.
- Cycle detection by modifying an existing edge.

4. Technologies Used

- Programming Language: C++
- Data Structures: Hash Table, Binary Search Tree, Graph, Binary Min-Heap, Queue
- Algorithms: Hashing, BFS, DFS, Dijkstra's Algorithm, Topological Sorting
- Platform: GitHub

5. Compilation and Execution

Compile the source code using a C++ compiler such as GCC:

g++ -std=c++11 Source_Code/Assignment4.cpp -o Assignment4

Run the program:

Windows:

Assignment4.exe

Linux / macOS:

./Assignment4

6. Repository Structure

DSA-Assignment-4-F24-0665/
│
├── README.md
│
├── Source_Code/
│   └── Assignment4.cpp
│
├── Screenshots/
│   ├── Hash_Table/
│   ├── BST/
│   ├── Graph/
│   ├── Dijkstra/
│   └── Topological_Sorting/
│
└── Report/
    └── Assignment4_Report.pdf

7. Learning Outcomes

Through this project, I aim to understand and demonstrate:

- Practical implementation of data structures in C++.
- Collision handling techniques in hashing.
- Searching, insertion, and deletion in Binary Search Trees.
- Graph representation and traversal.
- Shortest-path finding using Dijkstra's algorithm.
- Priority-based processing using a Binary Min-Heap.
- Dependency management using Topological Sorting.
- Cycle detection in directed graphs.

Submitted by: Momina Bibi
Roll Number: F24-0665
University: University of Haripur
Department: Information Technology

Assignment 4 – Data Structures and Algorithms
