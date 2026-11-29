// 1222. Queens That Can Attack the King
#include "common.h"

class Solution {
    // dfs：从 (r,c) 出发沿方向 (dr,dc) 前进，遇到的第一个皇后即为可攻击者
    void dfs(int dr, int dc, int r, int c, const unordered_set<int>& q,
             vector<vector<int>>& res) {
        // 确保在棋盘范围内
        while (0 <= r && r <= 7 && 0 <= c && c <= 7) {
            if (q.count(r * 8 + c)) { // 检查当前位置是否是皇后的位置
                res.push_back({r, c}); // 添加结果并结束搜索
                break;
            }
            r += dr; // 向指定方向移动一行
            c += dc; // 向指定方向移动一列
        }
    }

public:
    vector<vector<int>> queensAttacktheKing(vector<vector<int>>& queens,
                                            vector<int>& king) {
        // 将所有皇后的坐标编码进集合 q 以 O(1) 时间复杂度查找
        unordered_set<int> q;
        for (auto& v : queens) q.insert(v[0] * 8 + v[1]);

        vector<vector<int>> res; // 存储结果

        // 遍历 8 个可能的方向，从 king 的位置开始搜索
        static const int dirs[8][2] = {{-1,-1},{-1,0},{-1,1},{0,1},{1,1},{1,0},{1,-1},{0,-1}};
        for (int t = 0; t < 8; t++) {
            dfs(dirs[t][0], dirs[t][1], king[0], king[1], q, res);
        }
        return res;
    }
};
