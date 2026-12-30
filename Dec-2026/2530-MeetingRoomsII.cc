#include <cassert>
#include <queue>
#include <vector>

using namespace std;

// 3 ms
class Solution {
public:
  int minMeetingRooms(vector<vector<int>>& intervals) {
    // Note: intervals[i] = [starti, endi] is incorrect
    // it should be intervals[i] = [starti, endi)
    // because: [[13,15],[1,13]] -> return 1;

    // sort and calculate
    auto cmp = [](
        const pair<int, int>& lhs, const pair<int, int>& rhs){
      // 1. earlier time first
      // 2. meeting end first
      if (lhs.first == rhs.first) return lhs.second > rhs.second;
      return lhs.first > rhs.first;
    };

    priority_queue<
      pair<int, int>, 
      vector<pair<int, int>>, 
      decltype(cmp)> queue;
    
    for (const vector<int>& interval : intervals) {
      queue.emplace(interval[0], 1);
      queue.emplace(interval[1], -1);
    }

    int overlap = 0;
    int max_overlap = 0;
    while(!queue.empty()) {
      overlap += queue.top().second;
      queue.pop();
      max_overlap = max(max_overlap, overlap);
    }
    return max_overlap;
  }
};

// 24 ms
class Solution0 {
public:
  int minMeetingRooms(vector<vector<int>>& intervals) {
    // return the maximum overlap number of all time
    // prefix sum (reverse)

    // Note: intervals[i] = [starti, endi] is incorrect
    // it should be intervals[i] = [starti, endi)
    // because: [[13,15],[1,13]] -> return 1;
    assert(!intervals.empty());

    // get minimum and maximum number
    int mint = INT_MAX;
    int maxt = INT_MIN;
    for (const vector<int>& interval : intervals) {
      mint = min(mint, interval[0]);
      maxt = max(maxt, interval[1]);
    }

    assert(maxt >= mint);
    int n = maxt - mint + 1;
    vector<int> overlap(n, 0);

    for (const vector<int>& interval : intervals) {
      ++overlap[interval[0] - mint];
      --overlap[interval[1] - mint];
    }

    int max_overlap = 0;
    int curr_overlap = 0;
    for (const int o : overlap) {
      curr_overlap += o;
      max_overlap = max(max_overlap, curr_overlap);
    }
    return max_overlap;
  }
};