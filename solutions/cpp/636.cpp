// 636. Exclusive Time of Functions
#include "common.h"

class Solution {
public:
    // 用栈维护正在运行的任务，记录开始时间与已累计子任务时间。
    vector<int> exclusiveTime(int n, vector<string>& logs) {
        vector<int> res(n, 0);
        stack<pair<int, int>> st; // (start_time, prev_exec_time)
        for (string& log : logs) {
            int p1 = log.find(':');
            int p2 = log.find(':', p1 + 1);
            int id = stoi(log.substr(0, p1));
            string op = log.substr(p1 + 1, p2 - p1 - 1);
            int time = stoi(log.substr(p2 + 1));
            if (op == "start") {
                st.push({time, 0});
            } else {
                auto [startTime, prev] = st.top(); st.pop();
                int duration = time - startTime + 1;
                res[id] += duration - prev;
                if (!st.empty()) {
                    auto top = st.top(); st.pop();
                    top.second += duration;
                    st.push(top);
                }
            }
        }
        return res;
    }
};
