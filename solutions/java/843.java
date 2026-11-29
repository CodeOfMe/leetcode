// 843. Guess the Word
import java.util.*;

// Master 是 LeetCode 提供的交互接口，这里给出最小自洽定义以便单文件编译
interface Master {
    int guess(String word);
}

class Solution {
    // 统计两个词相同位置相同字符的个数
    private int matchCount(String a, String b) {
        int m = 0;
        for (int i = 0; i < a.length() && i < b.length(); i++)
            if (a.charAt(i) == b.charAt(i)) m++;
        return m;
    }

    // 每次选“与其它候选词完全不匹配次数最少”的词去猜，再按返回匹配数过滤候选词
    public int findSecretWord(String[] wordlist, Master master) {
        int n = 0;
        List<String> cand = new ArrayList<>(Arrays.asList(wordlist));
        while (n < 6) {
            // 统计每个候选词与其它候选词完全不匹配的次数（对应 permutations 有序对）
            Map<String, Integer> cnt = new HashMap<>();
            for (String w1 : cand)
                for (String w2 : cand)
                    if (w1 != w2 && matchCount(w1, w2) == 0)
                        cnt.merge(w1, 1, Integer::sum);
            // 选不匹配次数最少的候选词作为猜测（取第一个最小，对应 Python min）
            String guess = cand.get(0);
            int best = cnt.getOrDefault(guess, 0);
            for (String w : cand) {
                int c = cnt.getOrDefault(w, 0);
                if (c < best) { best = c; guess = w; }
            }
            n = master.guess(guess);
            // 过滤：只保留与猜测词匹配数等于 n 的候选词
            List<String> next = new ArrayList<>();
            for (String w : cand) if (matchCount(w, guess) == n) next.add(w);
            cand = next;
        }
        return n;
    }
}
