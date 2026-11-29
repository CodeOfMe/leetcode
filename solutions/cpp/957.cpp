// 957. Prison Cells After N Days
#include "common.h"
class Solution {
public:
    vector<int> prisonAfterNDays(vector<int>& cells, int N) {
        int n = cells.size();
        int cur = 0;
        for (int i = 0; i < n; i++) if (cells[i]) cur |= (1 << i);
        unordered_map<int, int> dayOf;           // 状态 -> 天数
        unordered_map<int, int> state;           // 天数 -> 状态
        int day = 0;
        while (!dayOf.count(cur)) {
            dayOf[cur] = day;
            state[day] = cur;
            if (day == N) return toVec(cur, n);
            day++;
            int nxt = 0;                          // 两端恒 0，内部看两侧
            for (int i = 1; i < n - 1; i++) {
                int a = (cur >> (i - 1)) & 1, b = (cur >> (i + 1)) & 1;
                if (a == b) nxt |= (1 << i);
            }
            cur = nxt;
        }
        int start = dayOf[cur], period = day - start;
        int target = start + (N - start) % period;
        return toVec(state[target], n);
    }
    vector<int> toVec(int mask, int n) {
        vector<int> r(n);
        for (int i = 0; i < n; i++) r[i] = (mask >> i) & 1;
        return r;
    }
};
