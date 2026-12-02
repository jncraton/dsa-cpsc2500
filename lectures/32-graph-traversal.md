---
reading: '[Graph Traversals](https://opendsa-server.cs.vt.edu/OpenDSA/Books/CS3/html/GraphTraversal.html)'
teaching_goal: Students will understand the fundamental graph traversal algorithms
learning_objectives:
  - Describe the difference between DFS and BFS
  - Explain the use of stacks and queues in traversals
  - Identify the time complexity of both algorithms
  - Implement basic DFS and BFS logic
---

# Graph Traversals

## Overview

- Visit vertices in specific order
- Similar to tree traversals
- Useful for pathfinding and connectivity
- Handles cycles and disconnected components

## Handling Cycles

- Use a `visited` flag
- Initialize all vertices as unvisited
- Mark vertex as visited upon first encounter
- Prevents infinite loops in cyclic graphs

## Complete Traversal

- Start from an arbitrary vertex
- Ensures all components are visited

## Depth-First Search

- Follows one branch to its conclusion
- Uses a stack (implicitly via recursion)
- Explores "deep" before "wide"

---

![Maze DFS](https://upload.wikimedia.org/wikipedia/commons/transcoded/4/45/MAZE_30x20_DFS.ogv/MAZE_30x20_DFS.ogv.480p.vp9.webm)

## DFS Logic

- PreVisit: action before exploring neighbors
- Mark current vertex VISITED
- Recursively visit unvisited neighbors
- PostVisit: action after exploring neighbors

## DFS Implementation

```cpp
void DFS(Graph& G, int v, std::unordered_set<int>& visited) {
    if (visited.contains(v)) {
        return;
    }
    visited.insert(v);

    PreVisit(G, v);
    for (int neighbor : G.neighbors(v)) {
        DFS(G, neighbor, visited);
    }
    PostVisit(G, v);
}
```

---

[DFS Interactive Example](https://opendsa-server.cs.vt.edu/OpenDSA/Books/CS3/html/GraphTraversal.html#depth-first-search)

---

How does DFS behave on a graph with a cycle?

## Breadth-First Search

- Explores all neighbors first
- Uses a queue (FIFO)
- Explores "wide" before "deep"
- Good for finding shortest paths in unweighted graphs

---

[BFS Interactive Example](https://opendsa-server.cs.vt.edu/OpenDSA/Books/CS3/html/GraphTraversal.html#breadth-first-search)

---

![Maze BFS](https://upload.wikimedia.org/wikipedia/commons/f/f5/BFS-Algorithm_Search_Way.gif)

## BFS Logic

- Enqueue start vertex
- Mark start vertex VISITED
- While queue is not empty:
  1. Dequeue vertex v
  2. PreVisit(v)
  3. For each neighbor u of v:
     - If u is UNVISITED:
       - Mark u VISITED
       - Enqueue u
  4. PostVisit(v)

## BFS Implementation

```cpp
void BFS(Graph& G, int start) {
    std::queue<int> frontier;
    std::unordered_set<int> visited;

    visited.insert(start);
    frontier.push(start);

    while (!frontier.empty()) {
        int v = frontier.front();
        frontier.pop();

        PreVisit(G, v);
        for (int neighbor : G.neighbors(v)) {
            if (!visited.contains(neighbor)) {
                visited.insert(neighbor);
                frontier.push(neighbor);
            }
        }
        PostVisit(G, v);
    }
}```

---

Which algorithm is better for finding the shortest path?

## Complexity Analysis

- Time Complexity: $O(|V| + |E|)$
- Each vertex visited once
- Each edge explored once
- Space Complexity: $O(|V|)$
- Depends on stack/queue size

## Comparison

| Feature | DFS | BFS |
| --- | --- | --- |
| Data Structure | Stack (Recursion) | Queue |
| Strategy | Depth-first | Breadth-first |
| Best Use Case | Pathfinding/Cycles | Shortest Path |
| Memory | $O(\text{depth})$ | $O(\text{width})$ |

---

![Game Trees](https://upload.wikimedia.org/wikipedia/commons/d/da/Tic-tac-toe-game-tree.svg)
