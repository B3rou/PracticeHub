# Week 12 Lab Assignment: Adjacency Matrix Traversals (BFS/DFS) & Dijkstra's Algorithm

This folder contains my solutions for the Week 12 Data Structures laboratory assignments, completing template-based implementations for unweighted graph traversals and weighted shortest-path routing in C.

## Folder Structure

```text
📁 Week 12
├── 📄 q1.c        # Adjacency Matrix Graph, Array-Based Queue BFS & Recursive DFS
├── 📄 q2.c        # Dijkstra's Shortest Path Algorithm on a Weighted Adjacency Matrix
└── 📄 README.md   # Week 12 Lab Documentation

```

## File Index

* **[`q1.c`](https://www.google.com/search?q=./q1.c)** — **Unweighted Graph Traversals (BFS & DFS)**:
* Models course conflict relationships across 6 vertices (`D0`–`D5`) using a $6 \times 6$ Adjacency Matrix (`adj[MAX][MAX]`).
* Implements level-order traversal (`BFS`) via an array-based FIFO queue and depth-first traversal (`DFS`) via recursion starting from vertex `0`.


* **[`q2.c`](https://www.google.com/search?q=./q2.c)** — **Shortest Path Routing (Dijkstra's Algorithm)**:
* Computes minimum delivery costs from hub `0 (A)` to all other distribution centers (`A` through `Z`) on an undirected weighted graph.
* Implements greedy minimum-distance vertex selection (`enKucukMesafe`) and iterative edge relaxation in $O(V^2)$ time.