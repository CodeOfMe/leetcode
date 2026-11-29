// 779. K-th Symbol in Grammar
import java.util.*;
class Solution {
    public int kthGrammar(int n, int k) {
        // 如果 N 大于 1，递归计算前一层的值，并根据 K 的位置进行异或运算
        return (n > 1 ? kthGrammar(n - 1, (k + 1) / 2) ^ ((k - 1) % 2) : 0);
    }
}
