// 96. Unique Binary Search Trees
#include "common.h"
class Solution {
public:
    // 卡特兰数：n 个节点能构成的二叉搜索树数量
    int numTrees(int n) {
        if (n <= 1) return 1;

        // catalan[i] 表示 i 个节点的 BST 数量
        vector<int> catalan(n + 1, 0);
        catalan[0] = 1;
        catalan[1] = 1;

        for (int i = 2; i <= n; i++)
            for (int j = 0; j < i; j++)
                catalan[i] += catalan[j] * catalan[i - j - 1];

        return catalan[n];
    }
};
