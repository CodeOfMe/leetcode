// 96. Unique Binary Search Trees
class Solution {
    // 计算 n 个节点的二叉搜索树的数量（卡特兰数）
    public int numTrees(int n) {
        if (n <= 1) return 1;

        int[] catalan = new int[n + 1];
        // 初始化卡特兰数的前两个值
        catalan[0] = 1;
        catalan[1] = 1;

        for (int i = 2; i <= n; i++) {
            for (int j = 0; j < i; j++) {
                // 计算第 i 个节点时的卡特兰数值
                catalan[i] += catalan[j] * catalan[i - j - 1];
            }
        }

        return catalan[n];
    }
}
