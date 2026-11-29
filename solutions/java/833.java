// 833. Find And Replace in String
import java.util.*;
class Solution {
    public String findReplaceString(String s, int[] indices, String[] sources, String[] targets) {
        // dic: 起始位置 -> (源串, 目标串)
        Map<Integer, String[]> dic = new HashMap<>();
        for (int i = 0; i < sources.length; i++) {
            int pos = indices[i];
            if (pos <= s.length() && s.startsWith(sources[i], pos))
                dic.put(pos, new String[]{sources[i], targets[i]});
        }
        StringBuilder res = new StringBuilder();
        int j = 0;
        while (j < s.length()) {
            String[] p = dic.get(j);
            if (p != null) {
                res.append(p[1]);              // 拼接目标串
                j += p[0].length();            // 跳过源串
            } else {
                res.append(s.charAt(j));
                j++;
            }
        }
        return res.toString();
    }
}
