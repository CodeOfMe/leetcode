// 1104. Path In Zigzag Labelled Binary Tree
import java.util.*;
class Solution {
    public List<Integer> pathInZigZagTree(int label) {
        LinkedList<Integer> res = new LinkedList<>();
        res.addFirst(label);
        // 一路向根回溯，直到 label 为 1
        while (label != 1) {
            // 当前所在层（以 2 为底的对数向下取整）
            int d = (int) (Math.log(label) / Math.log(2));
            // 之字形特性算出相对本层起点的偏移
            int offset = (1 << (d + 1)) - label - 1;
            // 还原到正常编号后取父节点
            label = ((1 << d) + offset) / 2;
            res.addFirst(label);
        }
        return res;
    }
}
