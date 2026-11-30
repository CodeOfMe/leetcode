// 140. Word Break II
import java.util.*;

class Solution {
    // 判断字符串 s 是否可以被 wordDict 分割，并返回所有可能的分割方式
    public List<String> wordBreak(String s, List<String> wordDict) {
        Set<String> words = new HashSet<>(wordDict);
        int n = s.length();

        // 判断给定字符串是否可被字典中的单词分割
        boolean breakable = false;
        {
            List<Integer> rightmosts = new ArrayList<>();
            rightmosts.add(0);
            outer:
            for (int i = 1; i <= n; i++) {
                for (int lastIndex : rightmosts) {
                    if (words.contains(s.substring(lastIndex, i))) {
                        rightmosts.add(i);
                        if (i == n) { breakable = true; break outer; }
                        break;
                    }
                }
            }
        }

        // 使用队列进行广度优先搜索，状态为 (seq, i)
        List<String[]> q = new ArrayList<>();   // 每个状态存 {seq, i 的字符串表示}
        q.add(new String[]{"", "0"});
        List<String> res = new ArrayList<>();

        if (breakable) {
            for (int j = 1; j <= n; j++) {
                // new 初始为 q 的拷贝
                List<String[]> newq = new ArrayList<>(q);
                for (String[] st : q) {
                    String seq = st[0];
                    int i = Integer.parseInt(st[1]);
                    if (words.contains(s.substring(i, j))) {
                        // seq 与单词用空格拼接；seq 为空则直接是单词
                        String joined = seq.isEmpty() ? s.substring(i, j) : seq + " " + s.substring(i, j);
                        if (j == n) {
                            res.add(joined);
                        } else {
                            newq.add(new String[]{joined, String.valueOf(j)});
                        }
                    }
                }
                q = newq;
            }
        }
        return res;
    }
}
