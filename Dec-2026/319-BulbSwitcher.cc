#include <cmath>

class Solution {
public:
  int bulbSwitch(int n) {
    // e.g. 24 = 2*2*2*3
    // toggle when i == 1, 2, 3, 4, 6, 8, 12, 24
    // if number of factors is odd -> on, else -> off
    // <=> if is a squared number -> on, else -> off
    // return the number of squared number between 1 and n
    return (int) sqrt(n);
  }
};