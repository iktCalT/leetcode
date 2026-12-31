#include <algorithm>
#include <array>
#include <string>

class Solution {
public:
    bool isAnagram(std::string s, std::string t) {
        int m = s.size();
        int n = t.size();
        if (m != n) return false;

        std::array<int, 26> cnts;
        std::array<int, 26> cntt;
        std::fill(cnts.begin(), cnts.end(), 0);
        std::fill(cntt.begin(), cntt.end(), 0);

        for (int i = 0; i < m; ++i) {
            ++cnts[s[i]-'a']; ++cntt[t[i]-'a'];
        }

        for (int j = 0; j < 26; ++j) {
            if (cnts[j] != cntt[j]) return false;
        }

        return true;
    }
};