// 1263. Minimum Moves to Move a Box to Their Target Location
import java.util.*;
class Solution {
    // A* 节点：f = moves + 启发式，状态含人物与箱子位置
    static class Node {
        int f, moves, px, py, bx, by;
        Node(int f, int moves, int px, int py, int bx, int by) {
            this.f = f; this.moves = moves; this.px = px; this.py = py; this.bx = bx; this.by = by;
        }
    }

    // A* 搜索：状态为 (人物位置, 箱子位置)，启发式为箱子到目标的曼哈顿距离
    public int minPushBox(char[][] grid) {
        int m = grid.length, n = grid[0].length;
        int tX = 0, tY = 0, bX = 0, bY = 0, pX = 0, pY = 0;
        for (int r = 0; r < m; r++)
            for (int c = 0; c < n; c++) {
                if (grid[r][c] == 'T') { tX = r; tY = c; }
                if (grid[r][c] == 'B') { bX = r; bY = c; }
                if (grid[r][c] == 'S') { pX = r; pY = c; }
            }

        PriorityQueue<Node> heap = new PriorityQueue<>((a, b) -> a.f - b.f);
        heap.offer(new Node(Math.abs(tX - bX) + Math.abs(tY - bY), 0, pX, pY, bX, bY));
        Set<String> visited = new HashSet<>();
        int[][] dirs = {{0,1},{1,0},{-1,0},{0,-1}};

        while (!heap.isEmpty()) {
            Node cur = heap.poll();
            if (cur.bx == tX && cur.by == tY) return cur.moves;
            String key = cur.px + "," + cur.py + "," + cur.bx + "," + cur.by;
            if (visited.contains(key)) continue;
            visited.add(key);
            for (int[] d : dirs) {
                int dx = d[0], dy = d[1];
                int npX = cur.px + dx, npY = cur.py + dy;
                if (npX < 0 || npX >= m || npY < 0 || npY >= n || grid[npX][npY] == '#') continue;
                int nbX = cur.bx, nbY = cur.by;
                if (npX == cur.bx && npY == cur.by) {
                    nbX = cur.bx + dx; nbY = cur.by + dy;
                    if (nbX < 0 || nbX >= m || nbY < 0 || nbY >= n || grid[nbX][nbY] == '#') continue;
                    int nm = cur.moves + 1;
                    heap.offer(new Node(nm + Math.abs(tX - nbX) + Math.abs(tY - nbY), nm, npX, npY, nbX, nbY));
                } else {
                    heap.offer(new Node(cur.moves + Math.abs(tX - cur.bx) + Math.abs(tY - cur.by), cur.moves, npX, npY, cur.bx, cur.by));
                }
            }
        }
        return -1;
    }
}
