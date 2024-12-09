#pragma once
#include "graph.hh"
/** \file loader.hh
 *  Contains a function for loading a graph fron `stdin`.
 */

/** Loads the graph from `stdin`.
 *
 *  The input format consist of one line with a number and an adjecency matrix.
 *  Edges with value of `0` are ignored.
 *
 *  @return Loaded graph.
 */
extern Graph load_graph();
