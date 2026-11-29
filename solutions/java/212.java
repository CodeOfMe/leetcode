// 212. Word Search II
import java.util.*;

class Solution {
    static class Node {
        int[] ch = new int[26];
        int term = -1;
        Node() { Arrays.fill(ch, -1); }
    }
    List<Node> trie;
    int m, n;
    char[][] board;
    String[] words;
    boolean[][] visited;
    List<String> res;
    Set<String> resSet;

    private void explore(int i, int j, int cur) {
        visited[i][j] = true;
        int t = trie.get(cur).term;
        if (t >= 0 && !resSet.contains(words[t])) {
            res.add(words[t]);
            resSet.add(words[t]);
        }
        int[] dx = {-1, 1, 0, 0};
        int[] dy = {0, 0, -1, 1};
        for (int d = 0; d < 4; d++) {
            int x = i + dx[d], y = j + dy[d];
            if (x >= 0 && x < m && y >= 0 && y < n && !visited[x][y]) {
                int c = board[x][y] - 'a';
                if (c >= 0 && c < 26 && trie.get(cur).ch[c] != -1)
                    explore(x, y, trie.get(cur).ch[c]);
            }
        }
        visited[i][j] = false;
    }

    private int newNode() { trie.add(new Node()); return trie.size() - 1; }

    public List<String> findWords(char[][] board, String[] words) {
        this.board = board;
        this.words = words;
        m = board.length;
        n = m > 0 ? board[0].length : 0;
        trie = new ArrayList<>();
        newNode();
        for (int wi = 0; wi < words.length; wi++) {
            int cur = 0;
            for (char ch : words[wi].toCharArray()) {
                int c = ch - 'a';
                if (trie.get(cur).ch[c] == -1) trie.get(cur).ch[c] = newNode();
                cur = trie.get(cur).ch[c];
            }
            trie.get(cur).term = wi;
        }
        visited = new boolean[m][n];
        res = new ArrayList<>();
        resSet = new HashSet<>();
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) {
                int c = board[i][j] - 'a';
                if (c >= 0 && c < 26 && trie.get(0).ch[c] != -1) explore(i, j, trie.get(0).ch[c]);
            }
        return res;
    }
}
