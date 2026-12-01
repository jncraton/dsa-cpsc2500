---
reading: '[General Trees](https://opendsa-server.cs.vt.edu/OpenDSA/Books/CS3/html/GenTreeIntro.html), [Graph Introduction](https://opendsa-server.cs.vt.edu/OpenDSA/Books/CS3/html/GraphIntro.html), [Graph Implementations](https://opendsa-server.cs.vt.edu/OpenDSA/Books/CS3/html/GraphImpl.html)'
teaching_goal: Students will understand general tree structures and graph terminology and the two primary ways to represent graphs in memory.
learning_objectives:
  - Define general trees and their terminology
  - Implement a general tree ADT using first-child/next-sibling
  - Define vertices, edges, and degrees
  - Distinguish between directed and undirected graphs
  - Compare adjacency matrix and adjacency list representations
  - Analyze space and time complexity for both representations
---

# General Trees

---

![Tree](https://upload.wikimedia.org/wikipedia/commons/5/5f/Tree_(computer_science).svg){height=540px}

## Definition

- Finite set of nodes
- One designated root
- Nodes partitioned into disjoint subtrees
- Subtrees ordered left to right

## Terminology

- Out-degree or branching factor is number of children per node
- Binary tree is special case with branching factor of 2

## General Tree ADT

- Arbitrary number of children
- Binary trees are restricted cases
- Need flexible access to children

## Implementation Strategy

- First-child / Next-sibling
- `leftmostChild()`
- `rightSibling()`
- Children traversed like a list

## Preorder Traversal

- Visit root first
- Visit subtrees left to right

---

```cpp
static void preorder(GTNode root) {
  visit(root);
  if (!root.isLeaf()) {
    GTNode temp = root.leftmostChild();
    while (temp != null) {
      preorder(temp);
      temp = temp.rightSibling();
    }
  }
}
```

## Postorder Traversal

- Visit subtrees left to right
- Visit root last

## Inorder Traversal

- No generally defined meaning for general trees

# Graphs

---

![Graph](https://upload.wikimedia.org/wikipedia/commons/5/5b/6n-graf.svg){height=540px}

## Definition

- A graph $G = (V, E)$
- $V$ is a set of vertices (nodes)
- $E$ is a set of edges (connections)
- Edges connect pairs of vertices

## Terminology

- An edge connecting a vertex is **incident** to it
- Two vertices connected by an edge are **adjacent**
- Number of edges incident to a vertex is its **degree**
- A Sequence of vertices connected by edges is a **path**
- A path that starts and ends at the same vertex is a **cycle**

## Directed vs Undirected

- Undirected: Edges have no direction
- Directed (Digraph): Edges have a specific direction
- In-degree: Number of edges coming into a vertex
- Out-degree: Number of edges going out from a vertex

---

![Undirected Graph](https://upload.wikimedia.org/wikipedia/commons/b/bf/Undirected.svg){height=540px}

---

![Directed Graph (Digraph)](https://upload.wikimedia.org/wikipedia/commons/a/a2/Directed.svg){height=540px}

## Tree

- A connected acyclic undirected graph

## Weighted Graphs

- Edges can have associated costs or weights
- Weights represent distance, time, or capacity
- Weights are stored within the representation

---

![Weighted Graph](https://upload.wikimedia.org/wikipedia/commons/f/f0/Weighted_network.svg){height=540px}

## Sparse vs Dense

- Sparse: Few edges relative to vertices
- Dense: Many edges relative to vertices
- Complete: Every vertex connected to every other vertex
- Clique: Subgraph where all vertices are connected

---

![Complete Graph](https://en.wikipedia.org/wiki/File:Complete_graph_K5.svg){height=540px}

## Adjacency Matrix

- A $|\mathbf{V}| \times |\mathbf{V}|$ 2D array
- `matrix[i][j]` stores weight of edge $(i, j)$
- Space complexity: $O(|\mathbf{V}|^2)$
- Good for dense graphs
- Fast edge lookups: $O(1)$

## Adjacency List

- An array of linked lists
- Each index $i$ stores a list of neighbors for vertex $i$
- Space complexity: $O(|\mathbf{V}| + |\mathbf{E}|)$
- Good for sparse graphs
- Efficient for iterating over neighbors

## Comparison

| Feature | Adjacency Matrix | Adjacency List |
| --- | --- | --- |
| Space | $O(|\mathbf{V}|^2)$ | $O(|\mathbf{V}| + |\mathbf{E}|)$ |
| Edge Lookup | $O(1)$ | $O(\text{degree}(v))$ |
| Neighbor Iteration | $O(|\mathbf{V}|)$ | $O(\text{degree}(v))$ |
| Best Use Case | Dense Graphs | Sparse Graphs |

## Exercise

Given a graph with 5 vertices and 3 edges, calculate the total space required for an adjacency matrix if each entry is 4 bytes.

## Exercise

Which representation is better for a social network with 1 million users where each user has an average of 100 friends?
