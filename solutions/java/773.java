// 773. Sliding Puzzle
import java.util.*;
class Solution {
    public int slidingPuzzle(int[][] board) {
        int[][] moves = {{1,3},{0,2,4},{1,5},{0,4},{1,3,5},{2,4}};
        StringBuilder sb = new StringBuilder();
        for (int[] row : board)
            for (int c : row) sb.append(c);
        String s = sb.toString();
        Set<String> used = new HashSet<>();
        List<Object[]> q = new ArrayList<>();
        q.add(new Object[]{s, s.indexOf('0')});
        int cnt = 0;
        while (!q.isEmpty()) {
            List<Object[]> nw = new ArrayList<>();
            for (Object[] nd : q) {
                String cur = (String) nd[0];
                int i = (Integer) nd[1];
                used.add(cur);
                if (cur.equals("123450")) return cnt;
                for (int mv : moves[i]) {
                    char[] arr = cur.toCharArray();
                    char tmp = arr[i]; arr[i] = arr[mv]; arr[mv] = tmp;
                    String ns = new String(arr);
                    if (!used.contains(ns)) nw.add(new Object[]{ns, mv});
                }
            }
            cnt++;
            q = nw;
        }
        return -1;
    }
}
