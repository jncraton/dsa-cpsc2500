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
