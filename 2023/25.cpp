#include <algorithm>
#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/connected_components.hpp>
#include <boost/graph/stoer_wagner_min_cut.hpp>
#include <fstream>
#include <iostream>
#include <map>
#include <regex>
#include <string>
#include <vector>

typedef boost::adjacency_list<boost::vecS, boost::vecS, boost::undirectedS>
    graph_t;

using namespace std;

size_t part1(graph_t& graph) {
  // parity_map stores parity value for each vertex. vertices with different
  // parity will be on different side of min cut
  auto parity = boost::make_one_bit_color_map(
      boost::num_vertices(graph), boost::get(boost::vertex_index, graph));

  auto weights = boost::make_constant_property<graph_t::edge_descriptor>(1.0);
  boost::stoer_wagner_min_cut(graph, weights, boost::parity_map(parity));

  vector<pair<size_t, size_t>> edges_to_cut;
  auto rng = boost::make_iterator_range(boost::edges(graph));
  for (const auto& edge : rng) {
    auto src = boost::source(edge, graph);
    auto dst = boost::target(edge, graph);
    if (boost::get(parity, src) != boost::get(parity, dst)) {
      edges_to_cut.push_back({src, dst});
    }
  }

  for (auto& edge : edges_to_cut) {
    boost::remove_edge(edge.first, edge.second, graph);
  }

  vector<int> component(boost::num_vertices(graph));
  boost::connected_components(graph, component.data());

  return count(component.begin(), component.end(), 0)
         * count(component.begin(), component.end(), 1);
}

int main() {
  map<string, int> name_map;  // name xyz -> int
  int n = 0;

  graph_t g;
  string line;
  while (getline(cin, line)) {
    regex r("[\\w]+");
    vector<string> strs(sregex_token_iterator(line.begin(), line.end(), r),
                        sregex_token_iterator());

    if (!name_map.count(strs[0])) {
      name_map[strs[0]] = n++;
    }

    for (size_t i = 1; i < strs.size(); ++i) {
      if (!name_map.count(strs[i])) {
        name_map[strs[i]] = n++;
      }
      boost::add_edge(name_map[strs[0]], name_map[strs[i]], g);
    }
  }

  cout << "part1: " << part1(g) << endl;
}
