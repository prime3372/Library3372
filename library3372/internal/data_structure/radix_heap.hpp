// Repository: Library3372
// File: library3372/internal/data_structure/radix_heap.hpp
// URL: https://github.com/prime3372/Library3372/blob/main/library3372/internal/data_structure/radix_heap.hpp
// Author: prime3372
// License: CC0 1.0 Universal

#ifndef LIBRARY3372_LIBRARY3372_INTERNAL_DATA_STRUCTURE_RADIX_HEAP_HPP_
#define LIBRARY3372_LIBRARY3372_INTERNAL_DATA_STRUCTURE_RADIX_HEAP_HPP_

#include <bit>
#include <cassert>
#include <limits>
#include <optional>
#include <type_traits>
#include <vector>

#include "library3372/internal/type_traits/is_integer.hpp"

namespace library3372::internal {

// Monotone integer priority queue with adaptive stale-entry pruning
// https://en.wikipedia.org/wiki/Radix_heap
template <typename Key, typename Value>
  requires(is_unsigned_integer_v<Key> && !std::is_const_v<Key> &&
           !std::is_volatile_v<Key> && sizeof(Key) <= 8)
class RadixHeap {
 public:
  struct Entry {
    Key key;
    Value val;
  };

  RadixHeap() = default;

  explicit RadixHeap(long long prune_threshold)
      : prune_threshold_(prune_threshold) {
    assert(prune_threshold >= 0);
  }

  void push(Key key, const Value& val) {
    assert(key >= last_);
    ++pushes_;
    int b = std::bit_width((Key)(key ^ last_));
    buckets_[b].push_back({key, val});
    non_empty_ |= (unsigned long long)(b != 0) << ((b - 1) & 63);
  }

  template <typename Pred> std::optional<Entry> pop(Pred is_valid) {
    while (true) {
      while (!buckets_[0].empty()) {
        Entry top = buckets_[0].back();
        buckets_[0].pop_back();
        if (is_valid(top.key, top.val)) return top;
      }
      if (non_empty_ == 0) return std::nullopt;
      int b = std::countr_zero(non_empty_) + 1;
      non_empty_ &= ~(1ULL << (b - 1));
      std::vector<Entry>& vec = buckets_[b];
      if (vec.size() == 1) {
        Entry top = vec[0];
        vec.clear();
        last_ = top.key;
        if (is_valid(top.key, top.val)) return top;
        continue;
      }
      if (pushes_ > prune_threshold_) {
        int write = 0;
        Key mn = 0;
        for (int i = 0; i < (int)vec.size(); ++i) {
          Entry x = vec[i];
          if (is_valid(x.key, x.val)) {
            if (write == 0 || x.key < mn) mn = x.key;
            vec[write++] = x;
          }
        }
        vec.resize(write);
        if (write > 0) {
          last_ = mn;
          unsigned long long added = 0;
          for (const Entry& x : vec) {
            int nb = std::bit_width((Key)(x.key ^ last_));
            buckets_[nb].push_back(x);
            added |= (unsigned long long)(nb != 0) << ((nb - 1) & 63);
          }
          non_empty_ |= added;
        }
      } else {
        Key mn = vec[0].key;
        for (int i = 1; i < (int)vec.size(); ++i) {
          if (vec[i].key < mn) mn = vec[i].key;
        }
        last_ = mn;
        unsigned long long added = 0;
        for (const Entry& x : vec) {
          int nb = std::bit_width((Key)(x.key ^ last_));
          buckets_[nb].push_back(x);
          added |= (unsigned long long)(nb != 0) << ((nb - 1) & 63);
        }
        non_empty_ |= added;
      }
      vec.clear();
    }
  }

 private:
  static constexpr int bucket_count = (int)sizeof(Key) * 8 + 1;

  Key last_ = 0;
  unsigned long long non_empty_ = 0;
  long long pushes_ = 0;
  long long prune_threshold_ = std::numeric_limits<long long>::max();
  std::vector<Entry> buckets_[bucket_count];
};

}  // namespace library3372::internal

#endif  // LIBRARY3372_LIBRARY3372_INTERNAL_DATA_STRUCTURE_RADIX_HEAP_HPP_
