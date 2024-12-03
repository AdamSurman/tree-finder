#include "loader.hh"
#include "graph.hh"
#include <iostream>
#include <sstream>
#include <string>

using std::cin, std::getline, std::string, std::stoi, std::stringstream;

Graph load_graph() {

  Graph graph;
  string buf;
  getline(cin, buf);
  const int size = stoi(std::move(buf));

  for (unsigned int i = 0; i < size; i++) {
    getline(cin, buf);
    stringstream ss(buf);
    for (unsigned int j = 0; j < i; j++) {
      string buf2;
      getline(ss, buf2, ' ' /* (space) */);
      const unsigned int num = stoi(buf2);
      graph.add_edge({{i, j}}, num);
    }
  }

  return graph;
}
