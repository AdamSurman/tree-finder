#include "resolver.hh"
#include "graph.hh"
#include <ctime>
#include <print>

using std::list;

list<list<Vertex>> subsets(list<Vertex> rest) {
  list<list<Vertex>> ret = {{}};
  // For each vertex in the rest of the set
  while (not rest.empty()) {
    // extract first
    const auto first = rest.front();
    rest.pop_front();
    // and calculate all subsets of the rest
    for (auto result : subsets(rest)) {
      result.push_front(first);
      ret.push_back(result);
    }
  }
  return ret;
}

/*
 * Finally, O(n^4).
 */
list<Graph> get_skeletons_from(const Vertex v, const Graph &graph) {
  list<Graph> ret;
  for (const auto &i : subsets(graph.adjacent_vertecies(v))) {
    Graph g;
    // Generate start of skeleton
    for (const auto j : i) {
      Edge e = {{v, j}};
      g.add_edge(e, *graph.edge_value(e));
    }
    for (auto j : i) {
      Graph reduced = graph;
      // Remove all already processed vertecies from graph with the exception
      // of `j` as it will be used as the base for getting other skeletons
      for (auto k : i)
        if (k == j) {
          for (auto l : graph.adjacent_edges(k)) {
            reduced.rem_edge(l);
          }
        }
      // Dont forget to remove `v` as well
      for (auto l : graph.adjacent_edges(v)) {
        reduced.rem_edge(l);
      }
      for (auto &rest : get_skeletons_from(j, reduced)) {
        rest.join_graph(g);
        ret.push_back(rest);
      }
    }
  }
  return ret;
}

list<Graph> get_sorted_skeletons(Graph &graph) {
  auto graphs = get_all_skeletons(graph);
  graphs.sort();
  return graphs;
}

list<Graph> get_all_skeletons(Graph &graph) {
  return get_skeletons_from(0, graph);
}

// int main() {
//   for (auto i : subsets({1, 2, 3, 4})) {
//     std::print("[ ");
//     for (auto j : i) {
//       std::print("{}, ", j);
//     }
//     std::println("]");
//   }
// }
