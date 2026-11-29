// 691. Stickers to Spell Word
import java.util.*;
class Solution {
    int[] cnt;
    int res;
    String[] sts;
    String tgt;

    // 带剪枝的 DFS：逐字符处理 target，必要时尝试一张能覆盖当前字符的贴纸
    void dfs(int[] dic, int used, int i) {
        if (i == tgt.length()) {
            res = Math.min(res, used);
            return;
        }
        int ch = tgt.charAt(i) - 'a';
        if (dic[ch] >= cnt[ch]) {
            dfs(dic, used, i + 1);
        } else if (used < res - 1) {
            for (String s : sts) {
                if (s.indexOf(tgt.charAt(i)) >= 0) {
                    for (char c : s.toCharArray()) dic[c - 'a']++;
                    dfs(dic, used + 1, i + 1);
                    for (char c : s.toCharArray()) dic[c - 'a']--;  // 回溯
                }
            }
        }
    }

    public int minStickers(String[] stickers, String target) {
        sts = stickers; tgt = target;
        cnt = new int[26];
        for (char c : target.toCharArray()) cnt[c - 'a']++;
        res = Integer.MAX_VALUE;
        dfs(new int[26], 0, 0);
        return res == Integer.MAX_VALUE ? -1 : res;
    }
}
