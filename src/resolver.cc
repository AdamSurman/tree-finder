// #include "resolver.hh"
#include "graph.hh"
#include <print>

using std::list, std::print, std::println;

list<list<Vertex>> comb(list<Vertex> rest) {
  if (rest.empty()) return {};
  list<list<Vertex>> ret;
  while (not rest.empty()) {
    auto result = {rest.front()};
    rest.pop_front();
    ret.emplace_back(result, comb(rest));
  }
  return ret;
}

int main() {
  for (auto i : comb({1, 2, 3, 4})) {
    print("[ ");
    for (auto j : i) {
      print("{}, ", j);
    }
    println("]");
  }
}
