// 1255. Maximum Score Words Formed by Letters
import java.util.*;
class Solution {
    // 回溯 DFS：每个单词跳过或选取（剩余字母足够时）；use 为空或单词耗尽即停
    private int dfs(String[] words, int[] score, int[] use, int i) {
        boolean any = false;
        for (int k = 0; k < 26; k++) if (use[k] > 0) { any = true; break; }
        if (!any || i >= words.length) return 0;
        int skip = dfs(words, score, use, i + 1);
        int take = 0;
        int[] need = use.clone();
        boolean formable = true;
        int sc = 0;
        for (char c : words[i].toCharArray()) {
            int k = c - 'a';
            if (need[k] == 0) { formable = false; break; }
            need[k]--;
            sc += score[k];
        }
        if (formable) take = sc + dfs(words, score, need, i + 1);
        return Math.max(skip, take);
    }
    public int maxScoreWords(String[] words, String letters, int[] score) {
        int[] use = new int[26];
        for (char c : letters.toCharArray()) use[c - 'a']++;
        return dfs(words, score, use, 0);
    }
}
