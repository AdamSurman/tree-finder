#include "graph.hh"
#include <cstdint>
#include <stdexcept>

using std::list;

bool Edge::operator==(const Edge &rhs) const {
  return (first == rhs.first and second == rhs.second) or
         (first == rhs.second and second == rhs.first);
}

Vertex std::hash<Edge>::operator()(const Edge &edge) const {
  return edge.first xor edge.second;
}

Graph::Graph(const std::unordered_map<Edge, uint64_t> &&edges)
    : edges(edges) {};

Graph::Graph() : Graph(std::unordered_map<Edge, uint64_t>()) {}

void Graph::add_edge(const Edge edge, const uint64_t value) {
  edges.insert({edge, value});
}

void Graph::rem_edge(const Edge searched) {
  auto it = edges.find(searched);
  if (it not_eq edges.end())
    edges.erase(it);
}

bool Graph::has_edge(const Edge edge) const { return edges.contains(edge); }

std::optional<uint64_t> Graph::edge_value(const Edge edge) const {
  try {
    return edges.at(edge);
  } catch (std::out_of_range) {
    return {};
  }
}

list<Edge> Graph::adjacent_edges(const Vertex vertex) const {
  list<Edge> ret;
  for (auto &[edge, value] : edges)
    if (edge.first == vertex or edge.second == vertex)
      ret.push_back(edge);
  return ret;
}

list<Vertex> Graph::adjacent_vertecies(const Vertex vertex) const {
  list<Vertex> ret;
  for (auto &[edge, value] : edges)
    if (edge.first == vertex)
      ret.push_back(edge.second);
    else if (edge.second == vertex)
      ret.push_back(edge.first);
  return ret;
}

void Graph::remove_adjecent_edges(const Vertex vertex) {
  for (auto &[edge, value] : edges)
    if (edge.first == vertex or edge.second == vertex)
      edges.erase(edge);
}

void Graph::join_graph(const Graph &other) {
  for (const auto [edge, value] : other.edges)
    if (not has_edge(edge))
      add_edge(edge, value);
}

uint64_t Graph::weight() const {
  uint64_t ret = 0;
  for (const auto &[edge, value] : edges)
    ret += value;
  return ret;
}

bool Graph::operator<(const Graph &rhs) const {
  return weight() < rhs.weight();
}
