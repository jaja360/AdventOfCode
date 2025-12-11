#include <iostream>
#include <sstream>
#include <vector>
#include <queue>
#include <unordered_set>
#include <unordered_map>

using namespace std;

struct Node {
  string name;
  vector<size_t> neighbors;
};

struct Graph {
  unordered_map<string, size_t> id;
  vector<Node> nodes;
};

Graph read_graph() {
  vector<string> order;
  unordered_map<string, vector<string>> raw;
  unordered_set<string> all;

  for (string line; getline(cin, line); ) {
    if (line.empty()) continue;
    const size_t dp = line.find(':');
    string from = line.substr(0, dp);

    order.push_back(from);
    all.insert(from);

    vector<string> to_nodes;
    stringstream ss(line.substr(dp + 2));
    for (string to; ss >> to; ) {
      to_nodes.push_back(to);
      all.insert(to);
    }

    raw.emplace(from, std::move(to_nodes));
  }

  // Create the full ordered list of names
  unordered_set<string> present(order.begin(), order.end());
  for (auto& name : all)
    if (!present.contains(name)) order.push_back(name);

  // Build id map
  unordered_map<string, size_t> id;
  id.reserve(order.size());
  for (size_t i = 0; i < order.size(); ++i) id[order[i]] = i;

  // Build nodes
  vector<Node> nodes(order.size());
  for (size_t i = 0; i < order.size(); ++i) {
    nodes[i].name = order[i];
    for (auto& nei : raw[order[i]])
      nodes[i].neighbors.push_back(id[nei]);
  }

  return Graph{id, nodes};
}

vector<size_t> topological_sort(const Graph& graph) {
  vector<size_t> indeg(graph.nodes.size());
  for (size_t u = 0; u < graph.nodes.size(); ++u)
    for (size_t v : graph.nodes[u].neighbors)
      ++indeg[v];

  queue<size_t> q;
  for (size_t i = 0; i < indeg.size(); ++i)
    if (indeg[i] == 0) q.push(i);

  vector<size_t> topo;
  while (!q.empty()) {
    size_t u = q.front();
    q.pop();
    topo.push_back(u);
    for (size_t v : graph.nodes[u].neighbors)
      if (--indeg[v] == 0) q.push(v);
  }
  return topo;
}

vector<size_t> count_paths_from(const Graph& graph,
                                const vector<size_t>& topo,
                                size_t start) {
  vector<size_t> dp(graph.nodes.size(), 0);
  dp[start] = 1;
  for (size_t u : topo)
    for (size_t v : graph.nodes[u].neighbors)
      dp[v] += dp[u];
  return dp;
}

int main() {
  const Graph graph = read_graph();
  const vector<size_t> topo = topological_sort(graph);

  // Part 1
  // const size_t you = graph.id.at("you");
  // const size_t out = graph.id.at("out");
  // const vector<size_t> dp = count_paths_from(graph, topo, you);
  // cout << dp[out] << endl;

  // Part 2
  const size_t svr = graph.id.at("svr");
  const size_t dac = graph.id.at("dac");
  const size_t fft = graph.id.at("fft");
  const size_t out = graph.id.at("out");
  const auto dp_svr = count_paths_from(graph, topo, svr);
  const auto dp_dac = count_paths_from(graph, topo, dac);
  const auto dp_fft = count_paths_from(graph, topo, fft);
  const size_t svr_dac_fft_out = dp_svr[dac] * dp_dac[fft] * dp_fft[out];
  const size_t svr_fft_dac_out = dp_svr[fft] * dp_fft[dac] * dp_dac[out];
  cout << svr_dac_fft_out + svr_fft_dac_out << endl;
}
