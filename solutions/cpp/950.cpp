// 950. Reveal Cards In Increasing Order
#include "common.h"
class Solution {
public:
    vector<int> deckRevealedIncreasing(vector<int>& deck) {
        sort(deck.begin(), deck.end());
        int n = deck.size();
        deque<int> q;                           // 指示器队列
        for (int i = 0; i < n; i++) q.push_back(i);
        vector<int> ans(n);
        for (int i = 0; i < n; i++) {
            ans[q.front()] = deck[i];           // 放最小的牌到队首位置
            q.pop_front();
            if (!q.empty()) { q.push_back(q.front()); q.pop_front(); } // 队首移到队尾
        }
        return ans;
    }
};
