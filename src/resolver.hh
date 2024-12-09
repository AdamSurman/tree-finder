#pragma once
#include "graph.hh"
#include <list>
/** \file resolver.hh
 *  Contains functions for generating spanning trees from a graph.
 */

/** Function genrates a list of spanning trees of given graph sorted by their total weight.
 *
 *  Generates a list of spannig trees using `get_all_spanning_trees()` and sorts it.
 *  @see get_all_spanning_trees()
 *
 *  @return A sorted list of spanning trees of a graph.
 */
std::list<Graph> get_sorted_spanning_trees(const Graph &);

/** Functon generats an unsorted list of given graph.
 *  
 *  @return An unsorted list of spanning trees of a graph.
 */
std::list<Graph> get_all_spanning_trees(const Graph &);
