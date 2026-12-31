#include <vector>
using namespace std;

class Solution {
public:
    int minLights(vector<int>& lights) {
        // for a interval of length l (l>0)
        // need max(1, (l+2)/3) bulbs. 
        // e.g. l == 4, need 2 bulbs
        int n = lights.size();
        // diff[i] = brightness[i] - brightness[i-1]
        // brightness[-1] = 0
        vector<int> diff (n+1, 0);
        for (int i = 0; i < n; ++i) {
            if (lights[i] <= 0) continue;
            int init = max(0, i-lights[i]);
            int end = min(n-1, i+lights[i]);
            ++diff[init];
            --diff[end+1];
        }

        // for (int d : diff) {cout << d << " ";}
        int brightness = 0;
        int consecutive = 0;
        int ans = 0;
        for (int i = 0; i <= n; ++i) {
            const int b = diff[i];
            brightness += b;
            if (brightness > 0 || i == n) {
                if (consecutive > 0) {
                    ans += max(1, (consecutive+2)/3);
                    consecutive = 0;
                }
            } else {
                ++consecutive;
            }
        }
        return ans;
    }
};