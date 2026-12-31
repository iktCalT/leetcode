#include <cassert>
#include <vector>

using namespace std;

class Solution {
public:
  int findCenter(vector<vector<int>>& edges) {
    // center must be in any 2 edges
    assert(edges.size() >= 2);
    for (int i = 0; i < 2; ++i) {
      for (int j = 0; j < 2; ++j) {
        if (edges[0][i] == edges[1][j]) return edges[0][i];
      }
    }
    return -1;
  }
};

class Solution0 {
public:
  int findCenter(vector<vector<int>>& edges) {
    // find out the node whose degree is greater than 1
    
    // number of nodes = number of edges + 1
    int n = edges.size() + 1;
    vector<bool> connected(n, false);
    for (const vector<int>& edge : edges) {
      if (connected[edge[0]]) return edge[0];
      if (connected[edge[1]]) return edge[1];
      connected[edge[0]] = !connected[edge[0]];
      connected[edge[1]] = !connected[edge[1]];
    }
    return 0;
  }
};