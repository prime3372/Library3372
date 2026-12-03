// Repository: Library3372
// File: benchmarks/graph/dijkstra/generators/corner_killer.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/graph/dijkstra/generators/corner_killer.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <utility>
#include <vector>

namespace {

struct Edge {
  int u;
  int v;
  long long c;
};

void emit_graph(int n, int s, const std::vector<Edge>& edges,
                const std::vector<int>& perm) {
  std::cout << n << ' ' << edges.size() << ' ' << perm[s] << '\n';
  for (const Edge& e : edges) {
    std::cout << perm[e.u] << ' ' << perm[e.v] << ' ' << e.c << '\n';
  }
}

void build_large_dist_radix(int n, int m, std::mt19937_64& rng,
                            const std::vector<int>& perm) {
  assert(n >= 100 && m >= n - 1);
  int unreach = 10;
  int n_chain = n - unreach;
  std::vector<Edge> edges;
  edges.reserve(m);

  // Path of cost 10^9 per edge pushes total distance past 2^48 while m >= 3n
  // triggers RadixHeap.
  for (int i = 0; i + 1 < n_chain; ++i) {
    edges.push_back({i, i + 1, 1000000000LL});
  }
  for (int i = 0; i < 20 && (int)edges.size() < m; ++i) {
    int u = n_chain + (i % unreach);
    int v = n_chain + ((i + 1) % unreach);
    edges.push_back({u, v, (i % 2 == 0) ? 0LL : 1000000000LL});
  }

  std::uniform_int_distribution<int> pdist(0, n_chain - 1);
  std::uniform_int_distribution<long long> cdist(0, 1000000000LL);
  while ((int)edges.size() < m) {
    int u = pdist(rng);
    int v = pdist(rng);
    if (u < v) std::swap(u, v);
    edges.push_back({u, v, cdist(rng)});
  }
  emit_graph(n, 0, edges, perm);
}

void build_zero_one_corner(int n, int m, std::mt19937_64& rng,
                           const std::vector<int>& perm) {
  assert(n >= 100 && m >= n);
  int gadget_end = 40;
  int unreach = 30;
  int bulk_end = n - unreach;
  std::vector<Edge> edges;
  edges.reserve(m);

  // Vertex 1 is first pushed at distance 1, then improved to 0 via a 0-edge
  // chain; 0-cycles and self-loops catch non-strict relaxation checks.
  edges.push_back({0, 1, 1});
  edges.push_back({0, 2, 0});
  for (int i = 2; i < 9; ++i) {
    edges.push_back({i, i + 1, 0});
  }
  edges.push_back({9, 1, 0});
  edges.push_back({3, 2, 0});
  edges.push_back({2, 2, 0});
  edges.push_back({2, 2, 1});
  edges.push_back({1, 10, 0});
  edges.push_back({1, 11, 1});
  edges.push_back({1, 12, 1});
  edges.push_back({10, 16, 1});
  edges.push_back({10, 16, 0});
  edges.push_back({10, 17, 0});
  edges.push_back({10, 17, 1});
  edges.push_back({17, gadget_end, 0});

  for (int i = 0; i < 40 && (int)edges.size() < m; ++i) {
    int u = bulk_end + (i % unreach);
    int v = bulk_end + ((i + 1) % unreach);
    edges.push_back({u, v, (i % 3 == 0) ? 0 : 1});
  }
  for (int i = gadget_end; i + 1 < bulk_end && (int)edges.size() < m; ++i) {
    edges.push_back({i, i + 1, (int)(rng() & 1ULL)});
  }

  std::uniform_int_distribution<int> vdist(gadget_end, bulk_end - 1);
  while ((int)edges.size() < m) {
    edges.push_back({vdist(rng), vdist(rng), (int)(rng() & 1ULL)});
  }
  emit_graph(n, 0, edges, perm);
}

void build_dial_corner(int n, int m, std::mt19937_64& rng,
                       const std::vector<int>& perm) {
  assert(n >= 400 && m >= n);
  int gadget_end = 260;
  int unreach = 30;
  int bulk_end = n - unreach;
  std::vector<Edge> edges;
  edges.reserve(m);

  // Edges of cost 256 catch bucket_count = max_cost off-by-one bugs; a 200-node
  // 0-weight chain inside bucket 0 catches range-for vector invalidation.
  edges.push_back({0, 1, 1});
  edges.push_back({0, 2, 256});
  edges.push_back({1, 3, 10});
  edges.push_back({2, 3, 10});
  edges.push_back({2, 7, 1});
  edges.push_back({0, 4, 256});
  edges.push_back({4, 5, 0});
  edges.push_back({0, 6, 100});
  edges.push_back({6, 5, 100});

  edges.push_back({0, 10, 0});
  for (int i = 10; i < 209; ++i) {
    edges.push_back({i, i + 1, 0});
  }
  edges.push_back({15, 14, 0});
  edges.push_back({10, 10, 0});
  edges.push_back({10, 10, 256});

  edges.push_back({0, 210, 200});
  edges.push_back({0, 211, 1});
  edges.push_back({211, 210, 1});
  edges.push_back({210, 212, 200});
  edges.push_back({210, 212, 3});
  edges.push_back({210, 213, 3});
  edges.push_back({210, 213, 200});
  edges.push_back({213, gadget_end, 1});

  for (int i = 0; i < 40 && (int)edges.size() < m; ++i) {
    int u = bulk_end + (i % unreach);
    int v = bulk_end + ((i + 1) % unreach);
    edges.push_back({u, v, (i * 37) % 257});
  }
  for (int i = gadget_end; i + 1 < bulk_end && (int)edges.size() < m; ++i) {
    edges.push_back({i, i + 1, (int)(rng() % 257ULL)});
  }

  std::uniform_int_distribution<int> vdist(gadget_end, bulk_end - 1);
  std::uniform_int_distribution<int> cdist(0, 256);
  while ((int)edges.size() < m) {
    edges.push_back({vdist(rng), vdist(rng), cdist(rng)});
  }
  emit_graph(n, 0, edges, perm);
}

}  // namespace

int main(int argc, char* argv[]) {
  assert(argc >= 4);
  int n = std::atoi(argv[1]);
  int m = std::atoi(argv[2]);
  int mode = std::atoi(argv[3]);
  assert(n >= 100 && m >= n && (mode == 0 || mode == 1 || mode == 2));

  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::mt19937_64 rng(0x7f4a7c159e3779b9ULL ^ ((unsigned long long)n << 32) ^
                      ((unsigned long long)m << 4) ^ (unsigned long long)mode);
  std::vector<int> perm(n);
  std::iota(perm.begin(), perm.end(), 0);
  std::shuffle(perm.begin(), perm.end(), rng);
  if (perm[0] == 0) std::swap(perm[0], perm[1]);

  if (mode == 0) {
    build_large_dist_radix(n, m, rng, perm);
  } else if (mode == 1) {
    build_zero_one_corner(n, m, rng, perm);
  } else {
    build_dial_corner(n, m, rng, perm);
  }
  return 0;
}
