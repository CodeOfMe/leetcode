// 913. Cat and Mouse
import java.util.*;
class Solution {
    // 忠实移植 Python 的递归 + 记忆化，-1 表示未知
    List<List<Integer>> G;
    int[] mouseVisited, catVisited;
    int[][] mouseWinMap, catWinMap;

    boolean isMouseWin(int mouse, int cat) {
        if (mouse == 0) return true;
        if (mouseWinMap[mouse][cat] != -1) return mouseWinMap[mouse][cat] == 1;
        mouseVisited[mouse] = 1;
        for (int mouseMove : G.get(mouse)) {
            if (mouseMove == 0 || (!G.get(cat).contains(mouseMove) && mouseMove != cat)) {
                if (mouseVisited[mouseMove] == 0) {
                    boolean flag = true;
                    for (int catMove : G.get(cat)) {
                        if (catMove != 0 && !isMouseWin(mouseMove, catMove)) { flag = false; break; }
                    }
                    if (flag) {
                        mouseVisited[mouse] = 0;
                        mouseWinMap[mouse][cat] = 1;
                        return true;
                    }
                }
            }
        }
        mouseVisited[mouse] = 0;
        mouseWinMap[mouse][cat] = 0;
        return false;
    }

    boolean isCatWin(int mouse, int cat) {
        if (mouse == 0) return false;
        if (catWinMap[mouse][cat] != -1) return catWinMap[mouse][cat] == 1;
        catVisited[cat] = 1;
        for (int mouseMove : G.get(mouse)) {
            if (mouseMove == 0 || (!G.get(cat).contains(mouseMove) && mouseMove != cat)) {
                boolean flag = true;
                for (int catMove : G.get(cat)) {
                    if (catMove != 0 && catVisited[catMove] == 0 && !isCatWin(mouseMove, catMove)) { flag = false; break; }
                }
                if (!flag) {
                    catVisited[cat] = 0;
                    catWinMap[mouse][cat] = 0;
                    return false;
                }
            }
        }
        catVisited[cat] = 0;
        catWinMap[mouse][cat] = 1;
        return true;
    }

    public int catMouseGame(int[][] graph) {
        G = new ArrayList<>();
        int n = graph.length;
        mouseVisited = new int[n];
        catVisited = new int[n];
        mouseWinMap = new int[n][n];
        catWinMap = new int[n][n];
        for (int i = 0; i < n; i++) {
            List<Integer> row = new ArrayList<>();
            for (int v : graph[i]) row.add(v);
            G.add(row);
            Arrays.fill(mouseWinMap[i], -1);
            Arrays.fill(catWinMap[i], -1);
        }
        if (isMouseWin(1, 2)) return 1;
        else if (isCatWin(1, 2)) return 2;
        else return 0;
    }
}
