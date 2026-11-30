// 767. Reorganize String
#include "common.h"
class Solution {
public:
    // 忠实还原 Python 的 Counter.most_common 贪心：每次取剩余频次最高的字符，
    // 若与上一个相同或计数为 0，则退到次高；都不可用则返回空串。
    // most_common 按频次降序、同频次保持首次出现顺序（稳定）。
    string reorganizeString(string S) {
        vector<int> cnt(26, 0);
        vector<int> order;
        for (char ch : S) {
            int idx = ch - 'a';
            if (cnt[idx] == 0) order.push_back(idx);
            cnt[idx]++;
        }
        int distinct = order.size();

        string res;
        int n = S.size();
        while ((int)res.size() < n) {
            // most_common：按 cnt 降序的稳定排序
            vector<int> mc = order;
            stable_sort(mc.begin(), mc.end(), [&](int a, int b) {
                return cnt[a] > cnt[b];
            });
            int i = 0;
            int c = mc[0];
            while (i + 1 < distinct &&
                   ((!res.empty() && res.back() == (char)(c + 'a')) || cnt[c] == 0)) {
                i++;
                c = mc[i];
            }
            if (cnt[c] == 0 || (!res.empty() && res.back() == (char)(c + 'a'))) {
                return "";
            }
            res += (char)(c + 'a');
            cnt[c]--;
        }
        return res;
    }
};
