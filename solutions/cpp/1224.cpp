// 1224. Maximum Equal Frequency
#include "common.h"

class Solution {
public:
    // cnt[num]: num 的出现次数；dic[f]: 出现次数为 f 的数字个数
    // std::map 的键天然有序，正好对应 Python 里 sorted(dic.keys())
    int maxEqualFreq(vector<int>& nums) {
        unordered_map<int, int> cnt;
        map<int, int> dic;

        // cnt = Counter(nums); dic = Counter(cnt.values())
        for (int x : nums) cnt[x]++;
        for (auto& kv : cnt) dic[kv.second]++;

        // 检查是否可以通过去掉最后一个元素使所有数字的出现次数相同，
        // 或者只剩一个出现次数为 1 的独特数字
        auto okay = [&]() -> bool {
            if (dic.size() == 1) {
                auto& p = *dic.begin();
                if (p.first == 1 || p.second == 1) return true;
            }
            if (dic.size() == 2) {
                auto it = dic.begin();
                int c1 = it->first, v1 = it->second;
                ++it;
                int c2 = it->first, v2 = it->second;
                if ((c2 - c1 == 1 && v2 == 1) || (c1 == 1 && v1 == 1)) return true;
            }
            return false;
        };

        int l = (int)nums.size();
        // 从右往左逐个移除元素，第一个满足 okay() 的前缀长度即为答案
        for (int idx = (int)nums.size() - 1; idx >= 0; idx--) {
            int num = nums[idx];
            if (okay()) return l;
            if (--dic[cnt[num]] == 0) dic.erase(cnt[num]); // dic[cnt[num]] -= 1，归零则 pop
            cnt[num] -= 1;
            if (cnt[num] > 0) dic[cnt[num]] += 1;
            l -= 1;
            if (okay()) return l;
        }
        return 0;
    }
};
