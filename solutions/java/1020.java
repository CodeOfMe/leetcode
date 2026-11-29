// 1020. Number of Enclaves
class Solution {
    int m, n;
    int[][] gA;

    // DFS：把与边界连通的陆地全部置 0
    private void dfs(int i, int j) {
        gA[i][j] = 0;
        int[] di = {i - 1, i + 1, i, i};
        int[] dj = {j, j, j - 1, j + 1};
        for (int k = 0; k < 4; k++) {
            int x = di[k], y = dj[k];
            if (x >= 0 && x < m && y >= 0 && y < n && gA[x][y] == 1) dfs(x, y);
        }
    }

    public int numEnclaves(int[][] A) {
        gA = A;
        m = A.length; n = A[0].length;
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                if (A[i][j] == 1 && (i == 0 || j == 0 || i == m - 1 || j == n - 1))
                    dfs(i, j);
        int sum = 0;
        for (int[] row : A)
            for (int v : row) sum += v;
        return sum;
    }
}
