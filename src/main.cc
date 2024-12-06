#include "graph.hh"
#include "loader.hh"
#include "resolver.hh"

int main() {
  auto graph = load_graph();

  auto sorted = get_sorted_skeletons(graph);

  // TODO: print
  
  return 0;
}
