// 37. Sudoku Solver
import java.util.*;
class Solution {
    // 行、列、宫集合 + 待填位置队列，DFS 回溯求解
    public void solveSudoku(char[][] board) {
        Set<Character>[] rows = new Set[9];
        Set<Character>[] cols = new Set[9];
        Set<Character>[] triples = new Set[9];
        for (int k = 0; k < 9; k++) { rows[k] = new HashSet<>(); cols[k] = new HashSet<>(); triples[k] = new HashSet<>(); }
        Deque<int[]> visit = new ArrayDeque<>();

        for (int r = 0; r < 9; r++) {
            for (int c = 0; c < 9; c++) {
                if (board[r][c] != '.') {
                    rows[r].add(board[r][c]);
                    cols[c].add(board[r][c]);
                    triples[(r / 3) * 3 + (c / 3)].add(board[r][c]);
                } else {
                    visit.addLast(new int[]{r, c});
                }
            }
        }

        dfs(board, rows, cols, triples, visit);
    }

    private boolean dfs(char[][] board, Set<Character>[] rows, Set<Character>[] cols,
                        Set<Character>[] triples, Deque<int[]> visit) {
        if (visit.isEmpty()) return true;

        int[] p = visit.peekFirst();
        int r = p[0], c = p[1];
        int t = (r / 3) * 3 + (c / 3);

        for (char dig = '1'; dig <= '9'; dig++) {
            if (!rows[r].contains(dig) && !cols[c].contains(dig) && !triples[t].contains(dig)) {
                board[r][c] = dig;
                rows[r].add(dig);
                cols[c].add(dig);
                triples[t].add(dig);

                visit.pollFirst(); // 移除队首位置

                if (dfs(board, rows, cols, triples, visit)) return true;

                visit.addFirst(p); // 回溯：把位置重新放回队首

                board[r][c] = '.';
                rows[r].remove(dig);
                cols[c].remove(dig);
                triples[t].remove(dig);
            }
        }
        return false;
    }
}
