// 1263. Minimum Moves to Move a Box to Their Target Location
#include "common.h"
class Solution {
    struct Node { int f, moves, px, py, bx, by; };
    struct Cmp { bool operator()(const Node& a, const Node& b) const { return a.f > b.f; } };
public:
    // A* 搜索：状态为 (人物位置, 箱子位置)，启发式为箱子到目标的曼哈顿距离
    int minPushBox(vector<vector<char>>& grid) {
        int m = grid.size(), n = grid[0].size();
        int tX, tY, bX, bY, pX, pY;
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 'T') { tX = r; tY = c; }
                if (grid[r][c] == 'B') { bX = r; bY = c; }
                if (grid[r][c] == 'S') { pX = r; pY = c; }
            }

        auto heuristic = [&](int bx, int by) { return abs(tX - bx) + abs(tY - by); };

        priority_queue<Node, vector<Node>, Cmp> heap;
        heap.push({heuristic(bX, bY), 0, pX, pY, bX, bY});
        set<array<int, 4>> visited;
        int dirs[4][2] = {{0,1},{1,0},{-1,0},{0,-1}};

        while (!heap.empty()) {
            Node cur = heap.top(); heap.pop();
            if (cur.bx == tX && cur.by == tY) return cur.moves;
            array<int, 4> key = {cur.px, cur.py, cur.bx, cur.by};
            if (visited.count(key)) continue;
            visited.insert(key);
            for (auto& d : dirs) {
                int dx = d[0], dy = d[1];
                int npX = cur.px + dx, npY = cur.py + dy;
                if (npX < 0 || npX >= m || npY < 0 || npY >= n || grid[npX][npY] == '#') continue;
                int nbX = cur.bx, nbY = cur.by;
                if (npX == cur.bx && npY == cur.by) {
                    nbX = cur.bx + dx; nbY = cur.by + dy;
                    if (nbX < 0 || nbX >= m || nbY < 0 || nbY >= n || grid[nbX][nbY] == '#') continue;
                    int nm = cur.moves + 1;
                    heap.push({nm + heuristic(nbX, nbY), nm, npX, npY, nbX, nbY});
                } else {
                    heap.push({cur.moves + heuristic(cur.bx, cur.by), cur.moves, npX, npY, cur.bx, cur.by});
                }
            }
        }
        return -1;
    }
};
