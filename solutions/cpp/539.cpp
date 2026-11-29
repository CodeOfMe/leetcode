// 539. Minimum Time Difference
#include "common.h"
class Solution {
public:
    // 忠实移植 Python：每个时间转分钟，排序后求相邻最小差，并考虑跨午夜。
    int getMinute(const string& t) {
        int h = (t[0] - '0') * 10 + (t[1] - '0');
        int m = (t[3] - '0') * 10 + (t[4] - '0');
        return h * 60 + m;
    }

    int findMinDifference(vector<string>& timePoints) {
        vector<int> tp;
        for (auto& t : timePoints) tp.push_back(getMinute(t));
        sort(tp.begin(), tp.end());
        int mn = INT_MAX;
        for (int i = 0; i < (int)tp.size() - 1; i++) {
            mn = std::min(mn, tp[i + 1] - tp[i]);
            if (mn == 0) return 0;
        }
        return std::min(mn, 1440 + tp[0] - tp[tp.size() - 1]);
    }
};
