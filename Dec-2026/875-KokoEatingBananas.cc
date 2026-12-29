#include <cassert>
#include <queue>
#include <unordered_map>
#include <vector>
using namespace std;

// binary search, 5ms
class Solution {
public:
    int minEatingSpeed(vector<int>& piles, int h) {
        // binary search
        int maxval = INT_MIN;
        for (int p : piles) {
            maxval = max(maxval, p);
        }

        int start = 1;
        int end = maxval+1;

        while (end > start) {
            int guess = (end + start) / 2;
            // O(lg(n)) * O(n) = O(nlg(n))
            if (possible(piles, h, guess)) {
                // can eat slower
                end = guess;
            } else {
                start = guess+1;
            }
        }
        
        return start;
    }

private:
    bool possible(const vector<int>& piles, const int h, const int guess) {
        // O(n)
        int need = 0;
        for (int p : piles) {
            need += (p+guess-1)/guess;
        }
        return need <= h;
    }
};

// TLE
struct Pile {
    // real value: val/folds
    int val;
    int count;
    int folds;

    int getk() const {
        return (val+folds-1)/folds;
    }
};

struct ComparePile {
    bool operator()(const Pile& lhs, const Pile& rhs) const {
        return lhs.getk() < rhs.getk();
    }
};

class Solution0 {
public:
    int minEatingSpeed(const vector<int>& piles, int h) {
        int n = piles.size();
        assert(n <= h);

        unordered_map<int, int> map;
        for (const int p : piles) {
            auto [it, success] = map.try_emplace(p, 1);
            if (!success) {
                ++it;
            }
        }

        priority_queue<Pile, vector<Pile>, ComparePile> heap;

        for (auto&[val, cnt] : map) {
            heap.emplace(val, cnt, 1);
        }

        h -= n;
        while(h > 0) {
            Pile p = heap.top();
            heap.pop();
            if (p.count <= h) {
                h -= p.count;
                ++p.folds;
                heap.push(p);
            } else {
                heap.push(p);
                break;
            }
        }

        return heap.top().getk();
    }
};