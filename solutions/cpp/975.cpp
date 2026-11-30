// 975. Odd Even Jump
#include "common.h"
class Solution {
public:
    int oddEvenJumps(vector<int>& A) {
        int n = A.size();
        vector<int> next_higher(n, 0), next_lower(n, 0);

        // 第一次遍历：每个位置的 next_higher（值不小于自己的最小值，相同取下标小者）
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        sort(order.begin(), order.end(), [&](int i, int j) {
            return A[i] != A[j] ? A[i] < A[j] : i < j;
        });
        stack<int> st;
        for (int i : order) {
            while (!st.empty() && st.top() < i) { next_higher[st.top()] = i; st.pop(); }
            st.push(i);
        }
        while (!st.empty()) st.pop();

        // 第二次遍历：next_lower
        sort(order.begin(), order.end(), [&](int i, int j) {
            return A[i] != A[j] ? A[i] > A[j] : i < j;
        });
        for (int i : order) {
            while (!st.empty() && st.top() < i) { next_lower[st.top()] = i; st.pop(); }
            st.push(i);
        }

        // 反向 DP：higher/lower 表示奇/偶跳能否从该位置到达终点
        vector<int> higher(n, 0), lower(n, 0);
        higher[n - 1] = lower[n - 1] = 1;
        int total = 1;
        for (int i = n - 2; i >= 0; i--) {
            higher[i] = lower[next_higher[i]];
            lower[i] = higher[next_lower[i]];
            total += higher[i];
        }
        return total;
    }
};
