#include "graph.hh"
#include "loader.hh"
#include "resolver.hh"
#include <cassert>
#include <print>

int main() {
  auto graph = load_graph();

  auto sorted = get_sorted_spanning_trees(graph);

  for (const auto &skeleton : sorted) {
    skeleton.print();
    std::println();
  }

  return 0;
}
