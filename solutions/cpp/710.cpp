// 710. Random Pick with Blacklist (忠实还原 Python 顺序挑选逻辑)
#include "common.h"
class Solution {
    unordered_set<int> forbidden, used;   // 黑名单与已用集合
    int n, cur;
public:
    Solution(int N, vector<int>& blacklist) : n(N), cur(0) {
        for (int v : blacklist) forbidden.insert(v);
    }
    int pick() {
        while (forbidden.count(cur)) cur++;   // 跳过禁止数字
        int num;
        if (cur < n) { num = cur; cur++; }
        else {
            num = *used.begin();   // 取已用集合之一
            used.erase(used.begin());
        }
        used.insert(num);   // 加入已用集合
        return num;
    }
};
