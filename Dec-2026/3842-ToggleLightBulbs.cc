#include <algorithm>
#include <unordered_map>
#include <vector>

using namespace std;

// 0ms
class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        array<int, 101> list;
        fill(list.begin(), list.end(), 0);
        for (const int b : bulbs) {
            ++list[b];
        }

        vector<int> ans;
        for (int i = 0; i < 101; ++i) {
            if (list[i] % 2)
                ans.push_back(i);
        }
        return std::move(ans);
    }
};

// 2ms
class Solution1 {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        __int128 list = 0;
        const __int128 one = 1;
        for (const int b : bulbs) {
            list = list ^ (one << b);
        }

        vector<int> ans;
        int idx = 0;
        while (list != 0) {
            if (list & one) ans.push_back(idx);
            list = list >> 1;
            ++idx;
        }
        return std::move(ans);
    }
};

// 5ms
class Solution0 {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        unordered_map<int, int> cnt;
        for (int b : bulbs) {
            ++cnt[b];
        }
        vector<int> ans;
        for (const auto& [i, c] : cnt) {
            if (c % 2) ans.push_back(i);
        }
        sort(ans.begin(), ans.end());
        return ans;
    }
};