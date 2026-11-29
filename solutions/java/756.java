// 756. Pyramid Transition Matrix
import java.util.*;
class Solution {
    // 忠实还原 Python 的 DFS：r 是当前行，q 是正在构建的下一行，i 是当前索引。
    Set<String> allowed;
    static final String CHARS = "ABCDEFG";

    private boolean dfs(String r, String q, int i) {
        int lenr = r.length();
        if (lenr == 1) return true; // 当前行长度为 1，金字塔构建成功
        for (int ci = 0; ci < 7; ci++) {
            char c = CHARS.charAt(ci);
            // 组合 r[i:i+2] + c（r[i:i+2] 越界时取剩余字符）
            String combo = r.substring(i, Math.min(i + 2, lenr)) + c;
            if (allowed.contains(combo)) {
                String qc = q + c;
                boolean branch = false;
                if (i == lenr - 2) {                 // 最后一对：尝试用下一行 q+c 递归
                    if (dfs(qc, "", 0)) branch = true;
                }
                if (!branch && dfs(r, qc, i + 1)) branch = true; // 否则推进 i
                if (branch) return true;
            }
        }
        return false;
    }

    public boolean pyramidTransition(String bottom, List<String> allowed) {
        this.allowed = new HashSet<>(allowed);
        return dfs(bottom, "", 0);
    }
}
