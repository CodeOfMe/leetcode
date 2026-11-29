// 841. Keys and Rooms
#include "common.h"
class Solution {
public:
    bool canVisitAllRooms(vector<vector<int>>& rooms) {
        // pool = 未访问房间集合，等价于未访问计数
        int n = (int)rooms.size();
        vector<char> visited(n, 0);
        stack<int> st; st.push(0);
        int remain = n;
        while (!st.empty()) {
            int cur = st.top(); st.pop();
            if (!visited[cur]) { visited[cur] = 1; remain--; }  // pool.discard(当前)
            for (int nex : rooms[cur])
                if (!visited[nex]) st.push(nex);                // nex 仍在 pool 才入栈
        }
        return remain == 0;
    }
};
