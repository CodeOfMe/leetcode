// 773. Sliding Puzzle
#include "common.h"
class Solution {
public:
    // BFS 逐层扩展，棋盘展平成字符串，到达 "123450" 返回层数
    int slidingPuzzle(vector<vector<int>>& board) {
        vector<vector<int>> moves = {{1,3},{0,2,4},{1,5},{0,4},{1,3,5},{2,4}};
        string s;
        for (auto& row : board)
            for (int c : row) s += char('0' + c);
        unordered_set<string> used;
        vector<pair<string,int>> q = {{s, (int)s.find('0')}};
        int cnt = 0;
        while (!q.empty()) {
            vector<pair<string,int>> nw;
            for (auto& [cur, i] : q) {
                used.insert(cur);
                if (cur == "123450") return cnt;
                for (int mv : moves[i]) {
                    string ns = cur;
                    swap(ns[i], ns[mv]);
                    if (!used.count(ns)) nw.push_back({ns, mv});
                }
            }
            cnt++;
            q = nw;
        }
        return -1;
    }
};
