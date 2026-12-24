#include <array>
#include <algorithm>
#include <iostream>
#include <string>

class Solution {
public:
  long long appealSum(std::string s) {
    std::array<int, 26> last;
    std::fill(last.begin(), last.end(), -1);
    const long long n = s.size();

    long long total = 0;
    for (int i = 0; i < n; ++i) {
      const int idx = s[i]-'a';
      long long gap = i-last[idx]-1;
      total -= gap*(gap+1)/2;

      last[idx] = i;
    }
    std::cout << total;

    const long long tgap = n+2; // total gaps inclusive
    const long long tmp = tgap*(tgap+1)/2;
    for (const int l : last) {
      // assume -1 and n are elements
      total += tmp;
      long long gap = n-l-1;
      total -= gap*(gap+1)/2 + 2*tgap - 1;
    }

    return total;
  }
};