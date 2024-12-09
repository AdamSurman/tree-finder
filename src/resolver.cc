#include "resolver.hh"
#include <queue>
#include <set>

using std::list;

template <typename T> bool not_in_list(const list<T> &l, const T &val) {
  for (const auto &item : l)
    if (item == val)
      return false;
  return true;
}

list<Graph> get_sorted_spanning_trees(const Graph &graph) {
  auto trees = get_all_spanning_trees(graph);
  trees.sort();
  return trees;
}

/// Interanlly used in `get_all_spanning_trees()`
/// @see get_all_spanning_trees()
struct SpT_Processor {
  /// WIP spanning tree.
  Graph tree;
  /// Set of vertecies in the tree.
  std::set<Vertex> vertecies;
};

list<Graph> get_all_spanning_trees(const Graph &graph) {
  list<Graph> sp_trees;
  std::queue<SpT_Processor> spt_q;
  spt_q.push(SpT_Processor(Graph(), {0}));

  while (not spt_q.empty()) {
    auto &processed = spt_q.front();
    bool finished = true;
    std::set<Graph> done;

    // get all edges connected to the tree and add them to the queue
    for (const auto v1 : processed.vertecies) {
      for (const auto v2 : graph.adjacent_vertecies(v1)) {
        if (processed.vertecies.contains(v2))
          continue;

        finished = false;
        auto new_spt = processed;

        new_spt.vertecies.insert(v2);
        const Edge edge = {v1, v2};
        new_spt.tree.add_edge(edge, *graph.edge_value(edge));

        // ensure that the algorithm doesnt generate duplicates
        // NOTE: the algorithm still generates duplicates
        if (done.contains(new_spt.tree))
          continue;

        done.insert(new_spt.tree);
        spt_q.push(new_spt);
      }
    }
    // if there are no more edges to be added the spanning tree is finished and
    // can be added to the list
    if (finished && not_in_list(sp_trees, processed.tree))
      sp_trees.push_back(processed.tree);

    spt_q.pop();
  }

  return sp_trees;
}
