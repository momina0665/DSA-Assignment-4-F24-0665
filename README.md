# Data Structures and Algorithms — Assignment 4

## Student Information

| Field | Details |
|---|---|
| Student Name | Momina Bibi |
| University Roll Number | F24-0665 |
| Section | A |
| Course | Data Structures and Algorithms |
| Assignment | Assignment 4 |
| Project Title | University/City Information and Navigation System |

## Project Overview

This project is a C++ application that demonstrates important data structures and algorithms through a university/city information and navigation system.

It uses Hashing to store and search place names, a Binary Search Tree (BST) to organize numerical keys, and a weighted undirected Graph to represent locations connected by roads.

The project also demonstrates:
- Breadth-First Search (BFS)
- Depth-First Search (DFS)
- Dijkstra's Shortest Path Algorithm
- Binary Min-Heap
- Topological Sorting
- Cycle Detection

## Personalized Parameters

The last two digits of my university roll number F24-0665 are used as RR.

| Parameter | Formula | Value |
|---|---|---|
| RR | Last two digits of roll number | 65 |
| T | Tens digit of RR | 6 |
| U | Units digit of RR | 5 |
| Hash Table Size | 11 + (RR mod 5) | 11 |
| Graph Start Vertex | RR mod 7 | 2 |
| Graph Destination | (RR + 3) mod 7 | 5 |

### BST Key Calculation

Formula:

`key_i = (RR + 13 * i) mod 100`

Generated keys:

`65, 78, 91, 4, 17, 30, 43, 56, 69, 82`

## Implemented Parts

### Part 1 — Hash Table and Collision Handling

- Hash function based on the ASCII sum of each place name.
- Separate Chaining using linked lists.
- Linear Probing using an array.
- Insertion, searching and deletion.
- Collision counting.
- Load factor calculation.

### Part 2 — Binary Search Tree (BST)

- Generation and insertion of ten personalized keys.
- Inorder Traversal.
- Preorder Traversal.
- Postorder Traversal.
- Height calculation.
- Finding minimum and maximum values.
- Searching for a required key.
- Deleting the root node.

### Part 3 — Graph Representation, BFS and DFS

- Seven selected Haripur locations represented as vertices.
- Weighted undirected graph.
- Adjacency List representation.
- Breadth-First Search (BFS).
- Depth-First Search (DFS).
- Google Maps route evidence.

### Part 4 — Dijkstra's Shortest Path Algorithm

- Dijkstra's algorithm using a self-implemented Binary Min-Heap.
- Heap insertion and extract-min operations.
- Shortest-distance calculation.
- Shortest-path reconstruction.
- Display of the first five heap operations.

### Part 5 — Topological Sorting and Cycle Detection

- Directed graph representing academic course dependencies.
- Kahn's Topological Sorting Algorithm.
- Indegree calculation.
- Array-based queue.
- Cycle detection.

## Technologies Used

- Programming Language: C++
- IDE: Visual Studio Code
- Compiler: GCC / G++
- Header Files: iostream, string, ctime

## Data Structures Used

- Arrays
- Linked Lists
- Binary Search Tree
- Graph
- Adjacency Lists
- Binary Min-Heap
- Queue

## Algorithms Used

- Hashing
- Linear Probing
- Separate Chaining
- BST Traversals
- BFS
- DFS
- Dijkstra's Algorithm
- Topological Sorting
- Cycle Detection

## How to Compile and Run

### Requirements

- Visual Studio Code or another C++ development environment.
- GCC/G++ compiler.

### Compile the Program

Open the terminal in the project folder and run:

```bash
g++ Assignment4.cpp -o Assignment4
```

### Run on Windows

```bash
Assignment4.exe
```

### Run on Linux

```bash
./Assignment4
```

## Repository Structure

```text
DSA-Assignment-4-F24-0665/
│
├── README.md
│
├── Assignment4.cpp
│
├── Screenshots/
│   ├── Part_1/
│   ├── Part_2/
│   ├── Part_3/
│   ├── Google_Maps_Evidence/
│   ├── Part_4/
│   └── Part_5/
│
└── Report/
    └── Assignment4_Report.pdf
```

## Google Maps Evidence

At least three original full-screen Google Maps screenshots are included as evidence.

Each screenshot shows:

- Starting
