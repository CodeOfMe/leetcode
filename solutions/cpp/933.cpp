// 933. Number of Recent Calls
#include "common.h"

class RecentCounter {
public:
    // 队列保存最近 3000ms 内的时间戳
    queue<int> q;

    int ping(int t) {
        q.push(t);
        while (q.front() < t - 3000) q.pop();
        return (int)q.size();
    }
};
