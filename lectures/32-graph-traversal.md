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

## Adjacency List Implementation

```cpp
#include <list>
#include <print>

struct Vertex {
  int data;
  std::list<int> edges;
};

class Graph {
  std::list<Vertex> vertices;

  auto vertexAt(int index) { return std::next(vertices.begin(), index); }

public:
  int addVertex(int data) {
    vertices.push_back({data, {}});
    return static_cast<int>(vertices.size()) - 1;
  }

  void addEdge(int from, int to) {
    if (from < 0 || to < 0 || from >= static_cast<int>(vertices.size()) ||
        to >= static_cast<int>(vertices.size()))
      return;

    vertexAt(from)->edges.push_front(to);
  }

  const std::list<int>& neighbors(int index) const {
    if (index < 0 || index >= static_cast<int>(vertices.size()))
      throw std::out_of_range("invalid vertex index");

    return std::next(vertices.cbegin(), index)->edges;
  }

  void print() const {
    for (auto &vertex : vertices) {
      std::print("{}: ", vertex.data);

      for (int destination : vertex.edges) {
        std::print("{} -> ", std::next(vertices.begin(), destination)->data);
      }

      std::println("nullptr");
    }
  }
};

int main() {
  Graph graph;

  int first = graph.addVertex(12);
  int second = graph.addVertex(99);
  int third = graph.addVertex(37);

  graph.addEdge(first, second);
  graph.addEdge(first, third);
  graph.addEdge(second, third);

  graph.print();

  for (int neighbor : graph.neighbors(first)) {
    std::print("{} ", neighbor);
  }
}
```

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
}
```

---

[BFS Interactive Example](https://opendsa-server.cs.vt.edu/OpenDSA/Books/CS3/html/GraphTraversal.html#breadth-first-search)

---

Which algorithm is better for finding the shortest path?

---

![Game Trees](https://upload.wikimedia.org/wikipedia/commons/d/da/Tic-tac-toe-game-tree.svg)
