// 1170. Compare Strings by Frequency of the Smallest Character
#include "common.h"
class Solution {
public:
    // f(s) = 最小字符的出现次数
    int freq(const string& s) {
        char minc = *min_element(s.begin(), s.end());
        return (int)count(s.begin(), s.end(), minc);
    }
    vector<int> numSmallerByFrequency(vector<string>& queries, vector<string>& words) {
        vector<int> f;
        for (auto& w : words) f.push_back(freq(w));
        sort(f.begin(), f.end());
        vector<int> res;
        for (auto& q : queries) {
            int v = freq(q);
            // 对应 bisect(f, v)：第一个 > v 的位置
            res.push_back((int)f.size() - (int)(upper_bound(f.begin(), f.end(), v) - f.begin()));
        }
        return res;
    }
};
