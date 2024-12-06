#pragma once
#include <cstdint>
#include <list>
#include <optional>
#include <unordered_map>
#include <utility>

typedef uint32_t Vertex;

struct Edge : std::pair<Vertex, Vertex> {
  bool operator==(const Edge &) const;
};

template <> struct std::hash<Edge> {
  Vertex operator()(const Edge &) const;
};

struct Graph {
  std::unordered_map<Edge, uint64_t> edges;

  Graph(const std::unordered_map<Edge, uint64_t> &&);

  Graph();

  void add_edge(const Edge, const uint64_t value);
  void rem_edge(const Edge);
  bool has_edge(const Edge) const;

  std::optional<uint64_t> edge_value(const Edge) const;

  std::list<Edge> adjacent_edges(const Vertex) const;
  std::list<Vertex> adjacent_vertecies(const Vertex) const;
  void remove_adjecent_edges(const Vertex);
  void join_graph(const Graph &);

  uint64_t weight() const;

  bool operator<(const Graph &) const;
};
