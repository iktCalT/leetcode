#include <algorithm>
#include <array>
#include <string>
using namespace std;

class Solution {
public:
    int minDeletion(string s, int k) {
        array<int, 26> cnt;
        fill(cnt.begin(), cnt.end(), 0);
        for (const char c : s) {
            ++cnt[c-'a'];
        }

        sort(cnt.begin(), cnt.end());
        int i = 0;
        for (; cnt[i] == 0; ++i) {}

        int ans = 0;
        for (i = i; i < 26-k; ++i) {
            ans += cnt[i];
        }
        return ans;
    }
};