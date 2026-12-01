# Week 11 Assignment: Adjacency Matrix, Bipartite Graphs & Dijkstra's Algorithm

This folder contains my solutions and detailed theoretical analyses for the Week 11 Data Structures assignments, covering matrix-based undirected graph representations, BFS 2-coloring bipartite verification, and weighted shortest-path routing with centrality analysis.

## Folder Structure

```text
📁 Week 11
├── 📄 q1.c           # Adjacency Matrix, Degree Computation & BFS Bipartite Check
├── 📄 q1_README.md   # Detailed Solution, Matrix Analysis & Odd-Cycle Explanation for Q1
├── 📄 q2.c           # Dijkstra's Shortest Path, Reverse Backtracking & Graph Centrality
├── 📄 q2_README.md   # Detailed Step Tables, Route Outputs & Centrality Analysis for Q2
├── 📄 q3.c           # Conflict Graph & Welch-Powell Exam Scheduling
├── 📄 q3_README.md   # Q3 Conflict Matrix, Chromatic Number & Dynamic Drop Analysis
└── 📄 README.md      # Week 11 Overview & Index
```

## File Index

* **[`q1.c`](./q1.c) & [`q1_README.md`](./q1_README.md)** — **Adjacency Matrix & Bipartite Verification**:
  * Dynamically allocates an $ n \times n $ Adjacency Matrix to model client-server network policies.
  * Computes individual vertex degrees and verifies the Handshaking Lemma ($ \sum \deg(v) = 2|E| $).
  * Uses BFS distance parity (`distance % 2`) to verify Bipartite partitioning ($U$ and $V$) and demonstrates odd-cycle conflicts when edge $ (2, 4) $ is dynamically added.

* **[`q2.c`](./q2.c) & [`q2_README.md`](./q2_README.md)** — **Dijkstra's Shortest Path & Centrality Analysis**:
  * Implements Dijkstra's algorithm on an undirected weighted graph with step-by-step `Known`, `Distance`, and `Path` table logging.
  * Reconstructs minimum-cost delivery routes (`A -> B` and `A -> D`) via reverse path backtracking.
  * Evaluates all-pairs Shortest Path Tree (SPT) total costs across vertices $ A $ through $ F $, identifying nodes **C** and **E** (total cost $ 11 $) as the most central hubs.

* **[`q3.c`](./q3.c) & [`q3_README.md`](./q3_README.md)** — **Conflict-Free Exam Scheduling (Welch-Powell Graph Coloring)**:
  - Automatically constructs an undirected conflict graph (Adjacency Matrix) from student-course enrollment lists across courses `d0` through `d5`.
  - Sorts vertices by descending degree and applies the Welch-Powell graph coloring algorithm to compute the chromatic number ($4$) and non-conflicting exam session groups.
  - Simulates dynamic enrollment updates (Student-4 dropping course `d4`), breaking the $K_4$ conflict clique and reducing the minimum required sessions from $4$ to $3$.