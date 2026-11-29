// 36. Valid Sudoku
import java.util.*;
class Solution {
    // 用行、列、宫三组集合记录数字出现情况，重复即无效
    public boolean isValidSudoku(char[][] board) {
        Set<Character>[] rows = new Set[9];
        Set<Character>[] cols = new Set[9];
        Set<Character>[] triples = new Set[9];
        for (int k = 0; k < 9; k++) { rows[k] = new HashSet<>(); cols[k] = new HashSet<>(); triples[k] = new HashSet<>(); }

        for (int i = 0; i < 9; i++) {
            for (int j = 0; j < 9; j++) {
                char c = board[i][j];
                if (c != '.') {
                    int t = (i / 3) * 3 + (j / 3);
                    if (rows[i].contains(c) || cols[j].contains(c) || triples[t].contains(c))
                        return false;
                    rows[i].add(c);
                    cols[j].add(c);
                    triples[t].add(c);
                }
            }
        }
        return true;
    }
}
