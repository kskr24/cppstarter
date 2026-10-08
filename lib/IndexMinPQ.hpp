#pragma once

#include <utility>
#include <vector>

class IndexMinPQ {
private:
  std::vector<std::pair<int, int>> heap; // {key, node}
  std::vector<int>                 pos;  // pos[node] = index in heap, or -1

  constexpr static int par(int i) { return (i - 1) / 2; }
  constexpr static int left(int i) { return (i << 1) + 1; }
  constexpr static int right(int i) { return (i << 1) + 2; }

  void swap_(int i, int j) {
    std::swap(heap[i], heap[j]);
    pos[heap[i].second] = i;
    pos[heap[j].second] = j;
  }

  void shift_up(int i) {
    while (i > 0 && heap[i].first < heap[par(i)].first) {
      swap_(i, par(i));
      i = par(i);
    }
  }

  void shift_down(int i) {
    int n = static_cast<int>(heap.size());
    while (true) {
      int smallest = i;
      int l        = left(i);
      int r        = right(i);

      if (l < n && heap[l].first < heap[smallest].first) {
        smallest = l;
      }
      if (r < n && heap[r].first < heap[smallest].first) {
        smallest = r;
      }
      if (smallest == i) {
        break;
      }
      swap_(i, smallest);
      i = smallest;
    }
  }

public:
  explicit IndexMinPQ(int n) : pos(n, -1) {}

  bool empty() const { return heap.empty(); }
  int  size() const { return static_cast<int>(heap.size()); }
  bool contains(int node) const { return pos[node] != -1; }

  void push(int node, int key) {
    heap.push_back({key, node});
    pos[node] = static_cast<int>(heap.size()) - 1;
    shift_up(pos[node]);
  }

  void decrease_key(int node, int key) {
    int i         = pos[node];
    heap[i].first = key;
    shift_up(i);
  }

  std::pair<int, int> pop_min() {
    auto res        = heap.front();
    pos[res.second] = -1;

    auto last = heap.back();
    heap.pop_back();

    if (!heap.empty()) {
      heap[0]          = last;
      pos[last.second] = 0;
      shift_down(0);
    }
    return res;
  }
};
