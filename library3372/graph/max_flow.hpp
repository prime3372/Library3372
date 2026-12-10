// Repository: Library3372
// File: library3372/graph/max_flow.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/graph/max_flow.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_GRAPH_MAX_FLOW_HPP_
#define LIBRARY3372_LIBRARY3372_GRAPH_MAX_FLOW_HPP_

#include <algorithm>
#include <cassert>
#include <concepts>
#include <limits>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>
#include <vector>

#include "library3372/internal/type_traits/is_integer.hpp"
#include "library3372/math/isqrt.hpp"

namespace library3372 {

// Dinic's algorithm and HLPP fallback
// https://en.wikipedia.org/wiki/Dinic%27s_algorithm
// https://en.wikipedia.org/wiki/Push%E2%80%93relabel_maximum_flow_algorithm
template <typename Cap>
  requires(internal::is_integer_v<Cap> && !std::same_as<Cap, bool> &&
           !std::is_const_v<Cap> && !std::is_volatile_v<Cap>)
class MaxFlow {
 public:
  struct Edge {
    int from;
    int to;
    Cap cap;
    Cap flow;
  };

  MaxFlow() = default;

  explicit MaxFlow(int n) : n_(n) {
    assert(0 <= n && n < std::numeric_limits<int>::max());
  }

  int add_edge(int from, int to, Cap cap) {
    assert(!flow_called_);
    assert(0 <= from && from < n_);
    assert(0 <= to && to < n_);
    if constexpr (internal::is_signed_integer_v<Cap>) assert(cap >= 0);
    assert(edges_.size() <
           (unsigned long long)(std::numeric_limits<int>::max() / 2));
    int id = (int)edges_.size();
    edges_.push_back({from, to, cap});
    if (cap > 1) all_unit_ = false;
    constexpr unsigned long long cap_sum_limit = 1ULL << 60;
    if (cap_sum_ < cap_sum_limit) {
      if ((unsigned __int128)cap >= cap_sum_limit - cap_sum_) {
        cap_sum_ = cap_sum_limit;
      } else {
        cap_sum_ += (unsigned long long)cap;
      }
    }
    return id;
  }

  Cap flow(int s, int t) {
    assert(0 <= s && s < n_);
    assert(0 <= t && t < n_);
    assert(s != t);
    if (flow_called_) {
      if (s == last_s_ && t == last_t_) return last_flow_;
      reset_caps();
    } else {
      flow_called_ = true;
      build_csr();
    }
    last_s_ = s;
    last_t_ = t;
    last_flow_ = csr_is_unit_ ? flow_unit(s, t) : flow_general(s, t);
    return last_flow_;
  }

  Edge get_edge(int i) const {
    assert(0 <= i && i < (int)edges_.size());
    const StoredEdge& e = edges_[i];
    return {e.from, e.to, e.cap, edge_flow(i)};
  }

  std::vector<Edge> edges() const {
    int m = (int)edges_.size();
    std::vector<Edge> result;
    result.reserve(m);
    if (flow_called_) {
      if (csr_is_unit_) {
        for (int i = 0; i < m; ++i) {
          const StoredEdge& e = edges_[i];
          result.push_back(
              {e.from, e.to, e.cap,
               (Cap)(e.cap - (Cap)(ulist_[edge_pos_[i]].rev_cap & 1U))});
        }
      } else {
        for (int i = 0; i < m; ++i) {
          const StoredEdge& e = edges_[i];
          result.push_back(
              {e.from, e.to, e.cap, (Cap)(e.cap - elist_[edge_pos_[i]].cap)});
        }
      }
    } else {
      for (int i = 0; i < m; ++i) {
        const StoredEdge& e = edges_[i];
        result.push_back({e.from, e.to, e.cap, 0});
      }
    }
    return result;
  }

  std::vector<bool> min_cut(int s, int t) const {
    assert(0 <= s && s < n_);
    assert(0 <= t && t < n_);
    assert(s != t);
    assert(flow_called_ && s == last_s_ && t == last_t_);
    RawVector<int> level(n_);
    RawVector<int> que(n_);
    if (csr_is_unit_) {
      dinic_bfs(s, -1, ulist_, level, que,
                [](const UnitEdge& e) { return (e.rev_cap & 1U) != 0; });
    } else {
      dinic_bfs(s, -1, elist_, level, que,
                [](const GeneralEdge& e) { return e.cap > 0; });
    }
    std::vector<bool> visited(n_);
    for (int i = 0; i < n_; ++i) {
      visited[i] = level[i] >= 0;
    }
    return visited;
  }

 private:
  template <typename T> struct DefaultInitAllocator : std::allocator<T> {
    template <typename U> struct rebind {
      using other = DefaultInitAllocator<U>;
    };

    using std::allocator<T>::allocator;

    template <typename U> void construct(U* p) noexcept { ::new ((void*)p) U; }

    template <typename U, typename... Args>
    void construct(U* p, Args&&... args) {
      ::new ((void*)p) U(std::forward<Args>(args)...);
    }
  };

  template <typename T>
  using RawVector = std::vector<T, DefaultInitAllocator<T>>;

  struct StoredEdge {
    int from;
    int to;
    Cap cap;
  };

  struct GeneralEdge {
    int to;
    int rev;
    Cap cap;
  };

  struct UnitEdge {
    int to;
    unsigned int rev_cap;
  };

  Cap edge_flow(int i) const {
    if (!flow_called_) return 0;
    const StoredEdge& e = edges_[i];
    if (csr_is_unit_) {
      return (Cap)(e.cap - (Cap)(ulist_[edge_pos_[i]].rev_cap & 1U));
    }
    return (Cap)(e.cap - elist_[edge_pos_[i]].cap);
  }

  void build_csr() {
    int m = (int)edges_.size();
    start_.assign(n_ + 1, 0);
    for (const StoredEdge& e : edges_) {
      ++start_[e.from + 1];
      ++start_[e.to + 1];
    }
    for (int i = 0; i < n_; ++i) {
      start_[i + 1] += start_[i];
    }

    std::vector<int> cur = start_;
    edge_pos_.resize(m);
    csr_is_unit_ = all_unit_;
    elist_.resize(all_unit_ ? 0 : 2 * m);
    ulist_.resize(all_unit_ ? 2 * m : 0);
    for (int i = 0; i < m; ++i) {
      const StoredEdge& e = edges_[i];
      int ui = cur[e.from]++;
      int vi = cur[e.to]++;
      edge_pos_[i] = ui;
      if (all_unit_) {
        ulist_[ui] = {e.to, ((unsigned int)vi << 1) | (unsigned int)e.cap};
        ulist_[vi] = {e.from, (unsigned int)ui << 1};
      } else {
        elist_[ui] = {e.to, vi, e.cap};
        elist_[vi] = {e.from, ui, 0};
      }
    }
  }

  void reset_caps() {
    int m = (int)edges_.size();
    if (csr_is_unit_) {
      for (int i = 0; i < m; ++i) {
        int ui = edge_pos_[i];
        unsigned int vi = ulist_[ui].rev_cap >> 1;
        ulist_[ui].rev_cap = (vi << 1) | (unsigned int)edges_[i].cap;
        ulist_[vi].rev_cap &= ~1U;
      }
    } else {
      for (int i = 0; i < m; ++i) {
        int ui = edge_pos_[i];
        int vi = elist_[ui].rev;
        elist_[ui].cap = edges_[i].cap;
        elist_[vi].cap = 0;
      }
    }
  }

  template <typename EdgeT, typename HasCap>
  void dinic_bfs(int s, int t, const RawVector<EdgeT>& list,
                 RawVector<int>& level, RawVector<int>& que,
                 HasCap has_cap) const {
    std::fill(level.begin(), level.end(), -1);
    level[s] = 0;
    int qh = 0;
    int qt = 0;
    que[qt++] = s;
    while (qh < qt) {
      int v = que[qh++];
      int next_level = level[v] + 1;
      for (int i = start_[v], end = start_[v + 1]; i < end; ++i) {
        const EdgeT& e = list[i];
        if (!has_cap(e) || level[e.to] >= 0) continue;
        level[e.to] = next_level;
        if (e.to == t) return;
        que[qt++] = e.to;
      }
    }
  }

  Cap flow_unit(int s, int t) {
    RawVector<int> level(n_);
    RawVector<int> iter(n_);
    RawVector<int> que(n_);
    auto has_cap = [](const UnitEdge& e) { return (e.rev_cap & 1U) != 0; };

    auto dfs = [&](auto& self, int v) -> bool {
      if (v == s) return true;
      int target_level = level[v] - 1;
      for (int &i = iter[v], end = start_[v + 1]; i < end;) {
        UnitEdge& e = ulist_[i];
        ++i;
        if (level[e.to] == target_level) {
          unsigned int rev = e.rev_cap >> 1;
          if ((ulist_[rev].rev_cap & 1U) != 0U && self(self, e.to)) {
            e.rev_cap |= 1U;
            ulist_[rev].rev_cap &= ~1U;
            return true;
          }
        }
      }
      level[v] = n_;
      return false;
    };

    int flow = 0;
    while (true) {
      dinic_bfs(s, t, ulist_, level, que, has_cap);
      if (level[t] == -1) break;
      std::copy(start_.begin(), start_.begin() + n_, iter.begin());
      int target_level = level[t] - 1;
      int pushed = 0;
      for (int i = start_[t], end = start_[t + 1]; i < end; ++i) {
        UnitEdge& e = ulist_[i];
        if (level[e.to] == target_level) {
          unsigned int rev = e.rev_cap >> 1;
          if ((ulist_[rev].rev_cap & 1U) != 0U && dfs(dfs, e.to)) {
            e.rev_cap |= 1U;
            ulist_[rev].rev_cap &= ~1U;
            ++pushed;
          }
        }
      }
      if (pushed == 0) break;
      flow += pushed;
    }
    if constexpr (sizeof(Cap) < sizeof(int)) {
      assert(flow <= (int)std::numeric_limits<Cap>::max());
    }
    return (Cap)flow;
  }

  Cap flow_general(int s, int t) {
    RawVector<int> level(n_);
    RawVector<int> iter(n_);
    RawVector<int> que(n_);
    auto has_cap = [](const GeneralEdge& e) { return e.cap > 0; };
    long long m = (long long)edges_.size();
    long long nm = (long long)n_ + m;
    unsigned __int128 sq_c = (unsigned __int128)isqrt(cap_sum_);
    unsigned __int128 dinic_bound = ((unsigned __int128)nm + cap_sum_) * sq_c;
    unsigned __int128 sq_m = (unsigned __int128)isqrt((unsigned long long)m);
    unsigned __int128 hlpp_bound =
        (unsigned __int128)n_ * (unsigned __int128)n_ * sq_m;
    bool allow_fallback = dinic_bound * 4 > hlpp_bound;
    long long dfs_calls = 0;
    int phases = 0;
    bool hit_limit = false;

    auto dfs = [&](auto& self, int v, Cap up) -> Cap {
      if (v == s) return up;
      if (allow_fallback &&
          ((++dfs_calls > 4LL * nm && phases >= 8) || dfs_calls > 16LL * nm)) {
        hit_limit = true;
        return 0;
      }
      Cap res = 0;
      int target_level = level[v] - 1;
      for (int &i = iter[v], end = start_[v + 1]; i < end; ++i) {
        GeneralEdge& e = elist_[i];
        if (level[e.to] != target_level) continue;
        Cap rev_cap = elist_[e.rev].cap;
        if (rev_cap == 0) continue;
        Cap rem = (Cap)(up - res);
        Cap d = self(self, e.to, rem < rev_cap ? rem : rev_cap);
        if (d > 0) {
          e.cap = (Cap)(e.cap + d);
          elist_[e.rev].cap = (Cap)(elist_[e.rev].cap - d);
          res = (Cap)(res + d);
          if (res == up) {
            if (d == rev_cap) ++i;
            return res;
          }
        }
        if (hit_limit) return res;
      }
      level[v] = n_;
      return res;
    };

    constexpr Cap cap_max = std::numeric_limits<Cap>::max();
    Cap flow = 0;
    while (flow < cap_max) {
      dinic_bfs(s, t, elist_, level, que, has_cap);
      if (level[t] == -1) break;
      ++phases;
      std::copy(start_.begin(), start_.begin() + n_, iter.begin());
      Cap f = dfs(dfs, t, (Cap)(cap_max - flow));
      flow = (Cap)(flow + f);
      if (hit_limit) {
        flow = (Cap)(flow + hlpp_rem(s, t, (Cap)(cap_max - flow)));
        break;
      }
      if (f == 0) break;
    }
#ifndef NDEBUG
    // Overflow detection
    if (flow == cap_max) {
      dinic_bfs(s, t, elist_, level, que, has_cap);
      assert(level[t] == -1);
    }
#endif
    return flow;
  }

  Cap hlpp_rem(int orig_s, int t, Cap rem_limit) {
    if (rem_limit == 0) return 0;
    int n = n_;
    std::vector<Cap> ex(n, 0);
    std::vector<int> h(n, n);
    std::vector<int> gap(n + 1, 0);
    std::vector<int> arc(start_.begin(), start_.begin() + n);
    std::vector<int> que(n);
    std::vector<std::vector<int>> buckets(n);
    int max_h = 0;
    Cap vs_pushed = 0;

    auto global_relabel = [&](bool phase2) {
      std::fill(h.begin(), h.end(), n);
      if (!phase2) std::fill(gap.begin(), gap.end(), 0);
      std::copy(start_.begin(), start_.begin() + n, arc.begin());
      for (int i = 0; i < n; ++i) {
        buckets[i].clear();
      }
      max_h = 0;
      if (phase2 && vs_pushed == 0) return;

      int root = phase2 ? orig_s : t;
      int root_h = phase2 ? 1 : 0;
      h[root] = root_h;
      if (!phase2) gap[0] = 1;
      if (phase2 && ex[root] > 0) {
        buckets[root_h].push_back(root);
        max_h = root_h;
      }
      int qh = 0;
      int qt = 0;
      que[qt++] = root;
      while (qh < qt) {
        int u = que[qh++];
        int nh = h[u] + 1;
        if (nh >= n) continue;
        for (int i = start_[u], end = start_[u + 1]; i < end; ++i) {
          const GeneralEdge& e = elist_[i];
          if (e.to == t || h[e.to] != n || elist_[e.rev].cap == 0) continue;
          h[e.to] = nh;
          if (!phase2) ++gap[nh];
          if (ex[e.to] > 0) {
            buckets[nh].push_back(e.to);
            if (nh > max_h) max_h = nh;
          }
          que[qt++] = e.to;
        }
      }
    };

    auto run_phase = [&](bool phase2) {
      int relabels = 0;
      while (max_h >= 0) {
        while (max_h >= 0 && buckets[max_h].empty()) --max_h;
        if (max_h < 0) break;
        int u = buckets[max_h].back();
        buckets[max_h].pop_back();
        if (ex[u] == 0 || h[u] >= n) continue;

        while (ex[u] > 0) {
          if (phase2 && u == orig_s && h[orig_s] == 1 && vs_pushed > 0) {
            Cap d = ex[u] < vs_pushed ? ex[u] : vs_pushed;
            vs_pushed = (Cap)(vs_pushed - d);
            ex[u] = (Cap)(ex[u] - d);
            if (ex[u] == 0) break;
          }
          if (arc[u] < start_[u + 1]) {
            GeneralEdge& e = elist_[arc[u]];
            if (e.cap > 0 && h[u] == h[e.to] + 1) {
              Cap d = ex[u] < e.cap ? ex[u] : e.cap;
              e.cap = (Cap)(e.cap - d);
              elist_[e.rev].cap = (Cap)(elist_[e.rev].cap + d);
              ex[u] = (Cap)(ex[u] - d);
              if (e.to != t && ex[e.to] == 0 && h[e.to] < n) {
                buckets[h[e.to]].push_back(e.to);
              }
              ex[e.to] = (Cap)(ex[e.to] + d);
            } else {
              ++arc[u];
            }
          } else {
            if (!phase2) {
              int old_h = h[u];
              --gap[old_h];
              if (gap[old_h] == 0) {
                for (int v = 0; v < n; ++v) {
                  if (old_h < h[v] && h[v] < n) {
                    --gap[h[v]];
                    h[v] = n;
                  }
                }
                h[u] = n;
                break;
              }
            }
            int min_nh = n;
            for (int i = start_[u], end = start_[u + 1]; i < end; ++i) {
              const GeneralEdge& e = elist_[i];
              if (e.to != u && e.cap > 0 && h[e.to] + 1 < min_nh) {
                min_nh = h[e.to] + 1;
              }
            }
            if (phase2 && u == orig_s && vs_pushed > 0 && 1 < min_nh) {
              min_nh = 1;
            }
            h[u] = min_nh;
            arc[u] = start_[u];
            ++relabels;
            if (min_nh < n) {
              if (!phase2) ++gap[min_nh];
              if (min_nh > max_h) max_h = min_nh;
            } else if (phase2) {
              relabels = 0;
              global_relabel(true);
              break;
            } else {
              break;
            }
            if ((long long)relabels >= 4LL * n) {
              relabels = 0;
              global_relabel(phase2);
              break;
            }
          }
        }
      }
    };

    global_relabel(false);
    if (h[orig_s] < n) {
      vs_pushed = rem_limit;
      ex[orig_s] = rem_limit;
      buckets[h[orig_s]].push_back(orig_s);
      if (h[orig_s] > max_h) max_h = h[orig_s];
      run_phase(false);
    }

    Cap pushed = ex[t];
    global_relabel(true);
    run_phase(true);
    return pushed;
  }

  int n_ = 0;
  bool all_unit_ = true;
  bool flow_called_ = false;
  bool csr_is_unit_ = false;
  int last_s_ = -1;
  int last_t_ = -1;
  Cap last_flow_ = 0;
  unsigned long long cap_sum_ = 0;
  std::vector<StoredEdge> edges_;
  std::vector<int> start_;
  RawVector<int> edge_pos_;
  RawVector<GeneralEdge> elist_;
  RawVector<UnitEdge> ulist_;
};

}  // namespace library3372

#endif  // LIBRARY3372_LIBRARY3372_GRAPH_MAX_FLOW_HPP_
