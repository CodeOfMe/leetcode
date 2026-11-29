// 749. Contain Virus
#include "common.h"
class Solution {
    // 忠实还原 Python：反复隔离边界最大的感染区，然后让其余感染区扩散，直到无新感染。
    // grid 值：1=活跃感染，0=未感染，2=已隔离。
    int N, M;
    vector<vector<int>>* Gp;
    const int DR[4] = {-1, 1, 0, 0};
    const int DC[4] = {0, 0, -1, 1};

    bool inb(int r, int c) { return r >= 0 && r < N && c >= 0 && c < M; }

    // 找出所有由 1 构成的连通区域
    vector<vector<pair<int,int>>> regions() {
        vector<vector<int>>& G = *Gp;
        vector<vector<pair<int,int>>> regs;
        vector<vector<bool>> seen(N, vector<bool>(M, false));
        for (int r = 0; r < N; r++) for (int c = 0; c < M; c++) {
            if (G[r][c] == 1 && !seen[r][c]) {
                vector<pair<int,int>> reg;
                vector<pair<int,int>> front;
                front.push_back({r, c}); seen[r][c] = true;
                while (!front.empty()) {
                    auto [cr, cc] = front.back(); front.pop_back();
                    reg.push_back({cr, cc});
                    for (int d = 0; d < 4; d++) {
                        int rr = cr + DR[d], cc2 = cc + DC[d];
                        if (inb(rr, cc2) && G[rr][cc2] == 1 && !seen[rr][cc2]) {
                            seen[rr][cc2] = true;
                            front.push_back({rr, cc2});
                        }
                    }
                }
                regs.push_back(reg);
            }
        }
        return regs;
    }

    // 区域边界（值为 0 的相邻格）
    set<pair<int,int>> boundary(const vector<pair<int,int>>& reg) {
        vector<vector<int>>& G = *Gp;
        set<pair<int,int>> bound;
        for (auto [r, c] : reg)
            for (int d = 0; d < 4; d++) {
                int rr = r + DR[d], cc = c + DC[d];
                if (inb(rr, cc) && G[rr][cc] == 0) bound.insert({rr, cc});
            }
        return bound;
    }

    // 隔离区域所需墙数
    int walls(const vector<pair<int,int>>& reg, const set<pair<int,int>>& bound) {
        vector<vector<int>>& G = *Gp;
        set<pair<int,int>> rs(reg.begin(), reg.end());
        int w = 0;
        for (auto [r, c] : bound)
            for (int d = 0; d < 4; d++) {
                int rr = r + DR[d], cc = c + DC[d];
                if (inb(rr, cc) && G[rr][cc] == 1 && rs.count({rr, cc})) w++;
            }
        return w;
    }

public:
    int containVirus(vector<vector<int>>& grid) {
        if (grid.empty()) return 0;
        Gp = &grid; N = grid.size(); M = grid[0].size();
        vector<vector<int>>& G = *Gp;
        int gwalls = 0;
        while (true) {
            auto regs = regions();
            if (regs.empty()) break;
            // 找出边界最大的区域（并列取先出现者，与 Python max 一致）
            int best = -1, bestb = -1;
            vector<set<pair<int,int>>> bs(regs.size());
            for (int i = 0; i < (int)regs.size(); i++) {
                bs[i] = boundary(regs[i]);
                if ((int)bs[i].size() > bestb) { bestb = bs[i].size(); best = i; }
            }
            gwalls += walls(regs[best], bs[best]);
            for (auto [r, c] : regs[best]) G[r][c] = 2; // 隔离
            // 新的感染扩散
            set<pair<int,int>> infected;
            for (int r = 0; r < N; r++) for (int c = 0; c < M; c++) if (G[r][c] == 1)
                for (int d = 0; d < 4; d++) {
                    int rr = r + DR[d], cc = c + DC[d];
                    if (inb(rr, cc) && G[rr][cc] == 0) infected.insert({rr, cc});
                }
            for (auto [r, c] : infected) G[r][c] = 1;
            if (infected.empty()) break;
        }
        return gwalls;
    }
};
