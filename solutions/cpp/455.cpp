// 455. Assign Cookies
#include "common.h"
class Solution {
public:
    // 贪心：升序排序后，最小需求配最小可满足的饼干（等价于 Python 降序后从尾部 pop）
    int findContentChildren(vector<int>& g, vector<int>& s) {
        sort(g.begin(), g.end());
        sort(s.begin(), s.end());
        int i = 0, j = 0, res = 0;
        while (i < (int)g.size() && j < (int)s.size()) {
            if (g[i] <= s[j]) { res++; i++; j++; }
            else { j++; }
        }
        return res;
    }
};
