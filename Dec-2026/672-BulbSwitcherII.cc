#include <algorithm>
#include <cassert>

class Solution {
public:
  int flipLights(int n, int presses) {
    // if presses == 1
    // n == 1 -> Button 1 = Button 3 = Button 4 != Button 2 -> 2
    // n == 2 -> Button 1; Button 2; Button 3 = Button 4 -> 3
    // n == 3 -> Button 1; Button 2; Button 3; Button 4 -> 4
    // n >= 4 -> 4
    // if presses == 1 -> return min(4, n+1);
    int diff = std::min(4, n+1);
    // e.g. n = 1000, diff = 4,
    // if presses == 0 -> e e e e -> 1
    // if presses == 1 -> o e e e -> 4
    // if presses == 2 -> o o e e / e e e e -> 6+1 = 7
    // if presses == 3 -> o o o e / o e e e -> 4+4 = 8
    // if presses == 4 -> o o o o / o o e e / e e e e -> 1+6+1=8
    // if presses == 5 -> e o o o / e o e e -> 4+4=8
    // if presses == 6 -> o o o o / o o e e / e e e e -> 1+6+1=8
    int min_odd = presses % 2;
    int max_odd = std::min(presses, diff - min_odd);
    int ans = 0;
    for (int odd = min_odd; odd <= max_odd; odd += 2) {
      // cout << diff << " " << odd << " " << comb(diff, odd) << "\n";
      ans += comb(diff, odd);
    }
    return ans;
  }

private:
  inline int comb(int total, int select) {
    assert(total >= select);
    int ans = 1;
    select = std::max(select, total-select);
    for (int i = total; i > select; --i) {
      ans *= i;
    }
    select = std::min(select, total-select);
    for (int i = 1; i <= select; ++i) {
      ans /= i;
    }
    return ans;
  }
};