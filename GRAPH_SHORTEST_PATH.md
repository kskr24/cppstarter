# Graph shortest-path algorithms — which one to use

Quick reference for picking the right shortest-path algorithm based on
graph properties (edge weights, size, single vs. all-pairs, etc.).

## Decision table

| Situation                                              | Algorithm              | Complexity           |
|---------------------------------------------------------|-------------------------|-----------------------|
| Unweighted (or all edges equal cost)                    | Plain BFS               | O(V + E)              |
| Weights only 0 or 1                                     | 0-1 BFS (deque)         | O(V + E)              |
| Non-negative weights, single source                     | Dijkstra                | O((V + E) log V)      |
| Negative weights allowed, single source                 | Bellman-Ford            | O(V · E)              |
| Negative weights, sparse graph, faster in practice      | SPFA (queue-based Bellman-Ford) | O(V · E) worst case |
| DAG (no cycles), any weights                             | Topological order + relax | O(V + E)            |
| All-pairs, dense graph or need all pairs anyway          | Floyd-Warshall          | O(V³)                 |
| All-pairs, sparse graph, non-negative after reweighting  | Johnson's algorithm     | O(V² log V + V·E)     |
| Need to detect negative cycles                           | Bellman-Ford            | O(V · E)              |
| Grid with weighted cells, want early exit / heuristic    | A* (Dijkstra + heuristic) | depends on heuristic |

## Details

### BFS (unweighted)
Every edge costs the same, so the first time a node is dequeued its
distance is final. Use a plain `visited[]`/`dist[]` array — do not use
a priority queue, it's unnecessary overhead.

### 0-1 BFS
Edge weights are only 0 or 1 (e.g. "free move" vs "cost 1 move", or
"same room" vs "new room"). Use a `deque`: push 0-weight edges to the
front, 1-weight edges to the back. Same O(V + E) complexity as BFS but
handles the two-weight case correctly.

### Dijkstra
Non-negative edge weights, single source. Use a min-heap
(`priority_queue` with `greater<>`, or a `std::set`/ordered map of
`(dist, node)` if you need to erase-and-reinsert to decrease a key).
Push `(dist, node)`, pop the smallest, skip stale entries where
`dist_popped > dist[node]`.

- Lazy-deletion heap (`priority_queue<pair<dist,node>, ..., greater<>>`) —
  see `dijkstra2` in [lib/Graphs.cpp](lib/Graphs.cpp) and
  [src/cses/1671.cpp](src/cses/1671.cpp). Simplest and fastest in
  practice — just allow duplicate entries and skip them when popped.
- Ordered-set with erase/reinsert — see `dijkstra1` in
  [lib/Graphs.cpp](lib/Graphs.cpp). No stale entries, but each
  decrease-key is `O(log V)` with a bigger constant than the heap.

**Never** use Dijkstra if any edge weight can be negative — it will
give wrong answers because it assumes a popped node's distance is
final.

### Bellman-Ford
Works with negative edges. Relax all `E` edges, `V - 1` times. Also
the standard way to detect a negative cycle: if any edge can still be
relaxed on the `V`-th iteration, a negative cycle is reachable from the
source.

### SPFA
Same guarantees as Bellman-Ford but only re-relaxes edges out of nodes
whose distance just improved (a queue-driven Bellman-Ford). Faster on
average, but worst case is the same `O(V · E)` — and it's vulnerable
to adversarial inputs, so don't rely on it for negative-cycle
detection.

### DAG shortest path
If the graph has no cycles, topologically sort the nodes and relax
edges in that order — one pass, `O(V + E)`, works with negative
weights too since there's no cycle to worry about.

### Floyd-Warshall
All-pairs shortest paths, `O(V³)`. Simple triple loop
(`k, i, j`). Only reasonable for small `V` (roughly `V <= 500`).
Handles negative edges (not negative cycles — those show up as
`dist[i][i] < 0`).

### Johnson's algorithm
All-pairs shortest paths on a sparse graph with negative edges (but no
negative cycles): run Bellman-Ford once from a virtual source to
reweight edges non-negative, then run Dijkstra from every node.
Better than Floyd-Warshall when `V` is large and `E` is close to `V`.

### A*
Same as Dijkstra but guided by a heuristic estimate of remaining
distance to the target, added to the priority. Only useful when you
have a single target (not all destinations) and a heuristic that never
overestimates the true remaining cost (admissible), e.g. Manhattan/
Euclidean distance on a grid.

## Common pitfalls

- Directed vs. undirected: only add the reverse edge if the problem
  actually says edges are bidirectional (see the fix in
  [src/cses/1671.cpp](src/cses/1671.cpp), which was adding a reverse
  edge for a one-way-flights problem).
- Dijkstra + negative weights = silently wrong answer, not a crash.
- Revisiting/relaxing without a proper "already finalized" or
  "already improved this pass" check can turn a BFS/Dijkstra into an
  infinite loop on graphs with cycles (see the fix in
  [src/cses/1194.cpp](src/cses/1194.cpp)).
