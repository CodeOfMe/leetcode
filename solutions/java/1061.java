// 1061. Lexicographically Smallest Equivalent String
import java.util.*;
class Solution {
    // 并查集父节点数组，root 返回给定字符对应的最小等价类代表字母
    int[] parent = new int[26];

    int root(int c) {
        return parent[c] == c ? c : root(parent[c]);
    }

    public String smallestEquivalentString(String A, String B, String S) {
        // 初始化每个小写字母为其自身父节点
        for (int i = 0; i < 26; i++) parent[i] = i;

        // 遍历字符串 A 和 B，合并它们对应的等价类
        for (int k = 0; k < A.length(); k++) {
            int p1 = root(A.charAt(k) - 'a');
            int p2 = root(B.charAt(k) - 'a');
            if (p1 <= p2)
                parent[p2] = p1; // 较大等价类的根指向较小等价类的根
            else
                parent[p1] = p2;
        }

        // 遍历字符串 S，返回每个字符对应的最小等价类代表字母构成的新字符串
        StringBuilder sb = new StringBuilder();
        for (int i = 0; i < S.length(); i++)
            sb.append((char) (root(S.charAt(i) - 'a') + 'a'));
        return sb.toString();
    }
}
