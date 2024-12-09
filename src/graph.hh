#pragma once
#include <cstdint>
#include <list>
#include <optional>
#include <unordered_map>
#include <utility>
/** \file graph.hh
 *  Contains the definiton of classes `Edge` and `Graph`.
 */

/// An `unsigned char` representing the index of a vertex.
typedef uint8_t Vertex;

/** A pair of vertecies representing an edge.
 *  The order of vertecies doesn't matter.
 *  Implements an equal operator and a hashing finction.
 */
struct Edge : std::pair<Vertex, Vertex> {
  /// Constructs `Edge` from 2 vertecies.
  /// The order of parameters doesn't matter.
  Edge(Vertex first, Vertex second);
  /// Ordering of vertecies doesnt matter
  bool operator==(const Edge &) const;
};

/// Contains a hashing function for `Edge`. "C++ has a terrible syntax.
template <> struct std::hash<Edge> {
  /// Ordering of vertecies doesnt matter
  Vertex operator()(const Edge &) const;
};
/** A graph of edges and their respective weights.
 *
 *  The graph is implemented as a hashmap with the edge being the key and its
 *  weight being the value.
 *
 *  Implement a handful of functions for manipulating the graph as well a
 *  printing function.
 */
struct Graph {
  /// Hashmap of edges and their weights.
  std::unordered_map<Edge, uint64_t> edges;

  /** An internal use constructor for initalising the hashmap manually.
   *  @param edges Is moved in.
   */
  Graph(const std::unordered_map<Edge, uint64_t> &&);

  /// External use constructor with no parameters initialises an empty hashmap.
  Graph();

  /// Adds an adge to the graph.
  /// @param edge The edge.
  /// @param value The weight of the edge.
  void add_edge(const Edge, const uint64_t value);
  /// Checks if the graph contains an edge.
  bool has_edge(const Edge) const;

  /** Gets the weight of an edge.
   *  @return The weight of the edge wrapped in `std::optional`.
   */
  std::optional<uint64_t> edge_value(const Edge) const;

  /// Returns a list of vertecies adjecent to a given vertex.
  std::list<Vertex> adjacent_vertecies(const Vertex) const;

  /// Joins the graph with another graph.
  void join_graph(const Graph &);

  /// Returns the total weight of all edges in the graph.
  uint64_t weight() const;

  /// Compares the total weights of two graphs.
  bool operator<(const Graph &) const;

  /// Checkes if two graphs contain the same edges.
  bool operator==(const Graph &) const;

  /** Prints the contents of a graph.
   *  
   *  The output is formated as:
   *  ```
   *  [*a* - *b*]: *weight*
   *  [*a* - *c*]: *weight*
   *  [*c* - *d*]: *weight*
   *  ...
   *  *total_weight*
   *  ```
   */
  void print() const;
};
