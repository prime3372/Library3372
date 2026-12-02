// Repository: Library3372
// File: benchmarks/tree/heavy_light_decomposition/solutions/library3372.cpp
// URL: https://github.com/prime3372/Library3372/blob/main/benchmarks/tree/heavy_light_decomposition/solutions/library3372.cpp
// Author: prime3372
// License: CC0 1.0 Universal

#include <iostream>
#include <utility>
#include <vector>

#include "library3372/data_structure/fenwick_tree.hpp"
#include "library3372/data_structure/segment_tree.hpp"
#include "library3372/internal/chrono/timer.hpp"
#include "library3372/internal/hash/hash_combine.hpp"
#include "library3372/tree/heavy_light_decomposition.hpp"

namespace {

struct Affine {
  unsigned int a;
  unsigned int b;
};

struct BiAffine {
  Affine fwd;
  Affine bwd;
};

Affine op_affine(const Affine& x, const Affine& y) {
  return {x.a * y.a, x.b * y.a + y.b};
}

BiAffine op_bi(const BiAffine& x, const BiAffine& y) {
  return {op_affine(x.fwd, y.fwd), op_affine(y.bwd, x.bwd)};
}

BiAffine e_bi() { return {{1U, 0U}, {1U, 0U}}; }

struct Query {
  int type;
  int a;
  int b;
  unsigned int c;
  unsigned int d;
};

}  // namespace

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n, m, q, root;
  std::cin >> n >> m >> q >> root;
  std::vector<std::pair<int, int>> edges(m);
  for (int i = 0; i < m; ++i) {
    std::cin >> edges[i].first >> edges[i].second;
  }
  std::vector<Affine> init_v(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> init_v[i].a >> init_v[i].b;
  }
  std::vector<Affine> init_e(m);
  for (int i = 0; i < m; ++i) {
    std::cin >> init_e[i].a >> init_e[i].b;
  }
  std::vector<Query> queries(q);
  for (int i = 0; i < q; ++i) {
    Query& qry = queries[i];
    std::cin >> qry.type;
    if (qry.type == 0 || qry.type == 1) {
      std::cin >> qry.a >> qry.c >> qry.d;
    } else if (qry.type == 2 || qry.type == 3) {
      std::cin >> qry.a >> qry.b >> qry.c;
    } else {
      std::cin >> qry.a;
    }
  }

  library3372::internal::Timer timer;
  library3372::HeavyLightDecomposition hld(n);
  for (const auto& [u, v] : edges) {
    hld.add_edge(u, v);
  }
  if (root == -1) {
    hld.build();
  } else {
    hld.build(root);
  }
  double build_sec = timer.elapsed();

  timer.reset();
  int built_cnt = (root == -1) ? n : hld.subtree(root).second;
  std::vector<signed char> in_comp(n, (root == -1) ? 1 : 0);
  if (root != -1) {
    for (int i = 0; i < built_cnt; ++i) {
      in_comp[hld.vertex(i)] = 1;
    }
  }
  std::vector<BiAffine> seg_v_init(built_cnt);
  std::vector<BiAffine> seg_e_init(built_cnt, e_bi());
  std::vector<unsigned long long> ft_v_init(built_cnt);
  std::vector<unsigned long long> ft_e_init(built_cnt, 0ULL);
  for (int i = 0; i < built_cnt; ++i) {
    int v = hld.vertex(i);
    seg_v_init[i] = {init_v[v], init_v[v]};
    ft_v_init[i] = init_v[v].b;
  }
  for (int e = 0; e < m; ++e) {
    if (in_comp[edges[e].first] == 0) continue;
    int p = hld.edge_id(e);
    seg_e_init[p] = {init_e[e], init_e[e]};
    ft_e_init[p] = init_e[e].b;
  }
  library3372::SegmentTree<BiAffine, op_bi, e_bi> seg_v(seg_v_init);
  library3372::SegmentTree<BiAffine, op_bi, e_bi> seg_e(seg_e_init);
  library3372::FenwickTree<unsigned long long> ft_v(ft_v_init);
  library3372::FenwickTree<unsigned long long> ft_e(ft_e_init);
  double init_sec = timer.elapsed();

  timer.reset();
  unsigned long long ans_hash = 0;
  for (const Query& qry : queries) {
    if (qry.type == 0) {
      int p = hld.id(qry.a);
      Affine fn{qry.c, qry.d};
      seg_v.set(p, {fn, fn});
      unsigned long long cur_b = ft_v.sum(p, p + 1);
      ft_v.add(p, (unsigned long long)qry.d - cur_b);
    } else if (qry.type == 1) {
      int p = hld.edge_id(qry.a);
      Affine fn{qry.c, qry.d};
      seg_e.set(p, {fn, fn});
      unsigned long long cur_b = ft_e.sum(p, p + 1);
      ft_e.add(p, (unsigned long long)qry.d - cur_b);
    } else if (qry.type == 2) {
      Affine comp{1U, 0U};
      hld.path_vertex(qry.a, qry.b, [&](int l, int r, bool rev) {
        BiAffine prod = seg_v.prod(l, r);
        comp = op_affine(comp, rev ? prod.bwd : prod.fwd);
      });
      unsigned int res = comp.a * qry.c + comp.b;
      ans_hash = library3372::internal::hash_combine(ans_hash,
                                                     (unsigned long long)res);
    } else if (qry.type == 3) {
      Affine comp{1U, 0U};
      hld.path_edge(qry.a, qry.b, [&](int l, int r, bool rev) {
        BiAffine prod = seg_e.prod(l, r);
        comp = op_affine(comp, rev ? prod.bwd : prod.fwd);
      });
      unsigned int res = comp.a * qry.c + comp.b;
      ans_hash = library3372::internal::hash_combine(ans_hash,
                                                     (unsigned long long)res);
    } else if (qry.type == 4) {
      auto [l, r] = hld.subtree(qry.a);
      unsigned long long res = ft_v.sum(l, r);
      ans_hash = library3372::internal::hash_combine(ans_hash, res);
    } else {
      auto [l, r] = hld.subtree(qry.a);
      unsigned long long res = ft_e.sum(l + 1, r);
      ans_hash = library3372::internal::hash_combine(ans_hash, res);
    }
  }
  double queries_sec = timer.elapsed();

  std::cout << "hash " << ans_hash << "\n";
  std::cout << "time build " << build_sec << "\n";
  std::cout << "time init " << init_sec << "\n";
  std::cout << "time queries " << queries_sec << "\n";
  return 0;
}
