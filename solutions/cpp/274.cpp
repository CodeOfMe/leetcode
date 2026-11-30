// 274. H-Index
#include "common.h"
class Solution {
public:
    int hIndex(vector<int>& citations) {
        // 升序排序后，从左往右找第一个满足 len-i <= citations[i] 的位置
        sort(citations.begin(), citations.end());
        int n = (int)citations.size();
        for (int i = 0; i < n; i++) {
            if (n - i <= citations[i]) return n - i;
        }
        return 0;
    }
};
