#include <array>

class Solution {
public:
  int fib(int n) {
    // dp + iteration (don't use recursion)
    // if (n <= 1) return n;
    std::array<int, 2> prev {0, 1};
    for (int i = 2; i <= n; ++i) {
      prev[i%2] = prev[0] + prev[1];
    }
    return prev[n%2];
  }
};