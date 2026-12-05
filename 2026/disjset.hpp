#ifndef DISJSET_HPP
#define DISJSET_HPP

#include <vector>

class DisjointSet {
 public:
  DisjointSet(int nElems) : parent(nElems, -1), size(nElems, 1) {}

  bool unionSet(int a, int b) {
    a = findSet(a);
    b = findSet(b);

    if (a == b) return false;  // already in same set
    if (size[a] < size[b]) std::swap(a, b);  // ensure 'a' is the largest

    parent[b] = a;
    size[a] += size[b];
    return true;
  }

  int findSet(int v) {
    if (parent[v] == -1) return v;
    return parent[v] = findSet(parent[v]);
  }

  int componentSize(int v) {
    return size[findSet(v)];
  }

  std::vector<size_t> allComponentSizes() {
    std::vector<size_t> sizes;
    for (size_t i = 0; i < parent.size(); ++i)
      if (parent[i] == -1)
        sizes.push_back(size[i]);
    return sizes;
  }

 private:
  std::vector<int> parent;
  std::vector<int> size;
};

#endif
