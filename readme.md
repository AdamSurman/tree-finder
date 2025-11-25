# Tree Finder

a program for finding all spanning trees of a weighted graph and sorting them by total weight

### Compile
```sh
mkdir build
c++ -o build/graph.o src/graph.cc src/graph.hh
c++ -o build/loader.o src/loader.cc src/loader.hh
c++ -o build/resolver.o src/resolver.cc src/resolver.hh
c++ -o build/main.o src/main.cc src/graph.hh src/loader.hh src/resolver.hh
ld -o build/tree-finder build/main.o build/graph.o build/loader.o build/resolver.o
```
---
build docs:
```sh
doxygen
```
