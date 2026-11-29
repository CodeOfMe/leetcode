// 819. Most Common Word
import java.util.*;
class Solution {
    // 用正则 \w+ 提取单词（字母/数字），转小写后统计非禁用词的最高频词
    public String mostCommonWord(String paragraph, String[] banned) {
        Set<String> bannedSet = new HashSet<>(Arrays.asList(banned));
        Map<String, Integer> dic = new HashMap<>();
        int mx0 = 0;
        String mx1 = "";
        int n = paragraph.length();
        int i = 0;
        while (i < n) {
            char c0 = paragraph.charAt(i);
            if (!isWord(c0)) { i++; continue; }
            StringBuilder sb = new StringBuilder();
            while (i < n && isWord(paragraph.charAt(i))) {
                char c = paragraph.charAt(i);
                if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
                sb.append(c);
                i++;
            }
            String w = sb.toString();
            if (bannedSet.contains(w)) continue;
            dic.put(w, dic.getOrDefault(w, 0) + 1);
            mx0 = Math.max(mx0, dic.get(w));
            if (mx0 == dic.get(w)) mx1 = w;
        }
        return mx1;
    }

    private boolean isWord(char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
    }
}
