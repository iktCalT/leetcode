#include <queue>
#include <unordered_map>
#include <vector>

using namespace std;

// Just iterate from 0 to 2^n-1
// because all previous states j of state i
// must be less than i (j < i)
class Solution {
public:
  int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
    vector<unsigned int> indegree(n, 0);
    for (const vector<int>& edge : edges) {
      int from = edge[0]; int to = edge[1];
      indegree[to] |= (one << from);
    }

    vector<int> max_scores(one<<n, INT_MIN);
    max_scores[0] = 0;

    for (unsigned int state = 0; state < (one << n); ++state) {
      if (max_scores[state] == INT_MIN) continue;
      int times = __builtin_popcount(state) + 1;
      for (int i = 0; i < n; ++i) {
        if (can_arrange(i, indegree, state)) {
          unsigned int new_state = state | (one << i);
          max_scores[new_state] = max(max_scores[new_state], max_scores[state] + score[i] * times);
        }
      }
    }

    return max_scores.back(); // all n bits are ones
  }

private:
  const unsigned int one = 1;

  // can arrange this node
  bool can_arrange(
      int idx, 
      const vector<unsigned int>& indegree, 
      unsigned int state) {
    return (state & (one<<idx)) == 0 // hasn't been arranged
          && ((~state) & indegree[idx]) == 0; // in-nodes are arranged
  }
};

// TLE, because 2^n hash set is slow 
// although accessing element is O(1), it is a large number
class Solution1 {
public:
  int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
    vector<unsigned int> indegree(n, 0);
    for (const vector<int>& edge : edges) {
      int from = edge[0]; int to = edge[1];
      indegree[to] |= (one << from);
    }

    vector<int> max_scores(one<<n, INT_MIN);
    max_scores[0] = 0;

    for (unsigned int state = 0; state < (one << n); ++state) {
      if (max_scores[state] == INT_MIN) continue;
      int times = __builtin_popcount(state) + 1;
      for (int i = 0; i < n; ++i) {
        if (can_arrange(i, indegree, state)) {
          unsigned int new_state = state | (one << i);
          max_scores[new_state] = max(max_scores[new_state], max_scores[state] + score[i] * times);
        }
      }
    }

    return max_scores.back(); // all n bits are ones
  }

private:
  const unsigned int one = 1;

  // can arrange this node
  bool can_arrange(
      int idx, 
      const vector<unsigned int>& indegree, 
      unsigned int state) {
    return (state & (one<<idx)) == 0 // hasn't been arranged
          && ((~state) & indegree[idx]) == 0; // in-nodes are arranged
  }
};

// wrong answer
struct Node0 {
  int in; // in degree
  vector<int> out; // out nodes

  Node0(int in) : in(in) {}
};

class Solution0 {
public:
  int maxProfit(int n, const vector<vector<int>>& edges, const vector<int>& score) {
    // greedy, find all nodes with in-degree = 0
    // choose the one with smallest value first.
    // DAG must have at least 1 node with in-degree = 0

    // construct
    unordered_map<int, Node0> map;
    for (int i = 0; i < n; ++i) { map.emplace(i, 0); }
    for (const auto& edge : edges) {
      // from node 
      map.at(edge[0]).out.push_back(edge[1]);

      // to node
      map.at(edge[1]).in += 1;
    }

    // for (const auto& [idx, node] : map) {
    //   cout << "idx: " << idx << " in: " << node.in 
    //        << " out: ";
    //   for (int out : node.out) { cout << out << " "; } 
    //   cout << "\n";
    // }

    // minimum element first
    auto cmp = [&](const int& lhs, const int& rhs) {
      return score[lhs] > score[rhs];
    };
    priority_queue<int, vector<int>, decltype(cmp)> heap(cmp);
    for (const auto& [idx, node] : map) {
      if (node.in == 0) { heap.push(idx); }
    }

    int current = 1;
    int ans = 0;
    while(!heap.empty()) {
      const int idx = heap.top();
      heap.pop();
      // cout << idx << " ";

      // update answer
      ans += score[idx]*current;
      ++current;

      // add new nodes to heap
      for (const int next : map.at(idx).out) {
        if (--map.at(next).in == 0) { heap.push(next); }
      }
    }

    return ans;
  }
};