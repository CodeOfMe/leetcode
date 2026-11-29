// 352. Data Stream as Disjoint Intervals (忠实移植 python3/352.py)
// 维护排序的 starts/ends（首尾放哨兵对应 ±inf），外加 used 集合去重。
// addNum 用二分定位插入位置并按相邻关系合并区间。
#include "common.h"
class SummaryRanges {
    vector<int> starts, ends;   // 首尾为哨兵，对应 Python 的 [-inf, inf]
    unordered_set<int> used;
public:
    SummaryRanges() {
        starts = {INT_MIN, INT_MAX};
        ends   = {INT_MIN, INT_MAX};
    }

    void addNum(int val) {
        if (used.count(val)) return;
        used.insert(val);
        int i = (int)(lower_bound(starts.begin(), starts.end(), val) - starts.begin()) - 1;
        if (ends[i] + 1 == val && val + 1 == starts[i + 1]) {
            // val 填补两个区间之间的间隙，合并
            starts.erase(starts.begin() + i + 1);
            ends.erase(ends.begin() + i);
        } else if (ends[i] + 1 == val) {
            ends[i] += 1;          // 紧邻当前区间结束点
        } else if (starts[i + 1] == val + 1) {
            starts[i + 1] -= 1;    // 紧邻下一个区间起始点
        } else if (val > ends[i]) {
            // 独立新区间，插入到 i+1
            starts.insert(starts.begin() + i + 1, val);
            ends.insert(ends.begin() + i + 1, val);
        }
    }

    vector<vector<int>> getIntervals() {
        vector<vector<int>> res;
        for (int i = 1; i + 1 < (int)starts.size(); i++)   // 去掉首尾哨兵
            res.push_back({starts[i], ends[i]});
        return res;
    }
};
