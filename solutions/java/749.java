// 749. Contain Virus
import java.util.*;
class Solution {
    // 忠实还原 Python：反复隔离边界最大的感染区，然后让其余感染区扩散，直到无新感染。
    // grid 值：1=活跃感染，0=未感染，2=已隔离。
    int N, M;
    int[][] G;
    int[] DR = {-1, 1, 0, 0};
    int[] DC = {0, 0, -1, 1};

    boolean inb(int r, int c) { return r >= 0 && r < N && c >= 0 && c < M; }

    // 找出所有由 1 构成的连通区域
    List<List<int[]>> regions() {
        List<List<int[]>> regs = new ArrayList<>();
        boolean[][] seen = new boolean[N][M];
        for (int r = 0; r < N; r++) for (int c = 0; c < M; c++) {
            if (G[r][c] == 1 && !seen[r][c]) {
                List<int[]> reg = new ArrayList<>();
                Deque<int[]> front = new ArrayDeque<>();
                front.push(new int[]{r, c}); seen[r][c] = true;
                while (!front.isEmpty()) {
                    int[] cur = front.pop();
                    reg.add(cur);
                    for (int d = 0; d < 4; d++) {
                        int rr = cur[0] + DR[d], cc = cur[1] + DC[d];
                        if (inb(rr, cc) && G[rr][cc] == 1 && !seen[rr][cc]) {
                            seen[rr][cc] = true;
                            front.push(new int[]{rr, cc});
                        }
                    }
                }
                regs.add(reg);
            }
        }
        return regs;
    }

    // 区域边界（值为 0 的相邻格）
    Set<String> boundary(List<int[]> reg) {
        Set<String> bound = new HashSet<>();
        for (int[] rc : reg)
            for (int d = 0; d < 4; d++) {
                int rr = rc[0] + DR[d], cc = rc[1] + DC[d];
                if (inb(rr, cc) && G[rr][cc] == 0) bound.add(rr + "," + cc);
            }
        return bound;
    }

    // 隔离区域所需墙数
    int walls(List<int[]> reg, Set<String> bound) {
        Set<String> rs = new HashSet<>();
        for (int[] rc : reg) rs.add(rc[0] + "," + rc[1]);
        int w = 0;
        for (String s : bound) {
            String[] p = s.split(",");
            int r = Integer.parseInt(p[0]), c = Integer.parseInt(p[1]);
            for (int d = 0; d < 4; d++) {
                int rr = r + DR[d], cc = c + DC[d];
                if (inb(rr, cc) && G[rr][cc] == 1 && rs.contains(rr + "," + cc)) w++;
            }
        }
        return w;
    }

    public int containVirus(int[][] grid) {
        if (grid.length == 0) return 0;
        G = grid; N = grid.length; M = grid[0].length;
        int gwalls = 0;
        while (true) {
            List<List<int[]>> regs = regions();
            if (regs.isEmpty()) break;
            // 找出边界最大的区域（并列取先出现者，与 Python max 一致）
            int best = -1, bestb = -1;
            List<Set<String>> bs = new ArrayList<>();
            for (int i = 0; i < regs.size(); i++) {
                Set<String> b = boundary(regs.get(i));
                bs.add(b);
                if (b.size() > bestb) { bestb = b.size(); best = i; }
            }
            gwalls += walls(regs.get(best), bs.get(best));
            for (int[] rc : regs.get(best)) G[rc[0]][rc[1]] = 2; // 隔离
            // 新的感染扩散
            Set<String> infected = new HashSet<>();
            for (int r = 0; r < N; r++) for (int c = 0; c < M; c++) if (G[r][c] == 1)
                for (int d = 0; d < 4; d++) {
                    int rr = r + DR[d], cc = c + DC[d];
                    if (inb(rr, cc) && G[rr][cc] == 0) infected.add(rr + "," + cc);
                }
            for (String s : infected) {
                String[] p = s.split(",");
                G[Integer.parseInt(p[0])][Integer.parseInt(p[1])] = 1;
            }
            if (infected.isEmpty()) break;
        }
        return gwalls;
    }
}
