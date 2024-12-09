#include "loader.hh"
#include <iostream>
#include <sstream>

using std::cin, std::getline, std::string, std::stoi, std::stringstream;

Graph load_graph() {

  Graph graph;
  string buf;
  getline(cin, buf);
  const int size = stoi(std::move(buf));

  for (unsigned char i = 0; i < size; i++) {
    getline(cin, buf);
    stringstream ss(buf);
    for (unsigned char j = 0; j < i; j++) {
      string buf2;
      getline(ss, buf2, ' ' /* (space) */);
      const unsigned int num = stoi(buf2);
      if (num not_eq 0)
        graph.add_edge({i, j}, num);
    }
  }

  return graph;
}
