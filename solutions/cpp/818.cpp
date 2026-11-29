// 818. Race Car
#include "common.h"
class Solution {
public:
    // BFS 分层搜索：状态是 (位置, 速度)，每层 cnt 加一；
    // 每步要么加速 (pos+speed, speed*2)，要么原地反向 (pos, ±1)。
    // 位置超出 [-20000, 20000] 的状态直接丢弃。
    int racecar(int target) {
        queue<pair<int,int>> q;
        q.push({0, 1});
        unordered_set<long long> used;
        auto key = [](int pos, int speed) -> long long {
            return ((long long)pos << 32) ^ (unsigned int)speed;
        };
        used.insert(key(0, 1));
        int cnt = 0;
        while (!q.empty()) {
            int sz = (int)q.size();
            for (int t = 0; t < sz; t++) {
                auto [pos, speed] = q.front(); q.pop();
                if (pos == target) return cnt;
                if (pos > 20000 || -20000 > pos) continue;
                long long k1 = key(pos + speed, speed * 2);
                if (!used.count(k1)) { used.insert(k1); q.push({pos + speed, speed * 2}); }
                if (speed > 0) {
                    long long k2 = key(pos, -1);
                    if (!used.count(k2)) { used.insert(k2); q.push({pos, -1}); }
                } else if (speed < 0) {
                    long long k3 = key(pos, 1);
                    if (!used.count(k3)) { used.insert(k3); q.push({pos, 1}); }
                }
            }
            cnt += 1;
        }
        return -1;
    }
};
