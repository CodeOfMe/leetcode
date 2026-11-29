// 990. Satisfiability of Equality Equations
import java.util.*;
class Solution {
    char[] parent = new char[26];

    // 带路径压缩的并查集 find
    char find(char c) {
        if (parent[c - 'a'] != c) parent[c - 'a'] = find(parent[c - 'a']);
        return parent[c - 'a'];
    }

    public boolean equationsPossible(String[] equations) {
        for (int i = 0; i < 26; i++) parent[i] = (char) ('a' + i);
        // 先合并等号约束
        for (String eq : equations) if (eq.charAt(1) == '=') {
            char rx = find(eq.charAt(0));
            char ry = find(eq.charAt(eq.length() - 1));
            parent[rx - 'a'] = ry;
        }
        // 再检查非等号约束
        for (String eq : equations) if (eq.charAt(1) == '!')
            if (find(eq.charAt(0)) == find(eq.charAt(eq.length() - 1))) return false;
        return true;
    }
}
