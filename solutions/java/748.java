// 748. Shortest Completing Word
import java.util.*;
class Solution {
    public String shortestCompletingWord(String licensePlate, String[] words) {
        // 统计 licensePlate 的小写字母频率（过滤非字母）
        int[] need = new int[26];
        for (char c : licensePlate.toCharArray())
            if (Character.isLetter(c)) need[Character.toLowerCase(c) - 'a']++;

        String best = null;
        int bestLen = Integer.MAX_VALUE;
        for (String word : words) {
            int[] cnt = new int[26];
            for (char c : word.toCharArray())
                if (Character.isLetter(c)) cnt[Character.toLowerCase(c) - 'a']++;
            // 判断 cnt 是否覆盖 need 中所有字母且数量足够
            boolean ok = true;
            for (int i = 0; i < 26; i++)
                if (need[i] > cnt[i]) { ok = false; break; }
            if (ok && word.length() < bestLen) { best = word; bestLen = word.length(); }
        }
        return best;
    }
}
