// 854. K-Similar Strings
import java.util.*;

class Solution {
    // 深搜 + 剪枝：每次找第一个不匹配位置 i，尝试把满足条件的 s[j] 换到 i
    public int kSimilarity(String s1, String s2) {
        int n = s1.length();
        char[] b = s2.toCharArray();
        // 栈，元素 (i, cnt, s)
        Deque<Object[]> stack = new ArrayDeque<>();
        stack.push(new Object[]{0, 0, s1.toCharArray()});

        int k = Integer.MAX_VALUE;
        while (!stack.isEmpty()) {
            Object[] top = stack.pop();
            int i = (int) top[0], cnt = (int) top[1];
            char[] s = (char[]) top[2];

            // 找到与 b 当前位置字符不同的第一个位置 i
            while (i < n && s[i] == b[i]) i++;

            if (i == n) {
                if (cnt < k) k = cnt;
            } else {
                // 寻找可交换位置 j：s[j] == b[i] 且 s[j] != b[j]
                for (int j = i + 1; j < n; j++) {
                    if (s[j] == b[i] && s[j] != b[j]) {
                        char[] ls = s.clone();
                        char tmp = ls[i]; ls[i] = ls[j]; ls[j] = tmp;
                        stack.push(new Object[]{i + 1, cnt + 1, ls});
                    }
                }
            }
        }
        return k;
    }
}
