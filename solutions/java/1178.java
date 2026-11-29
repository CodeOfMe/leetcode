// 1178. Number of Valid Words for Each Puzzle
import java.util.*;
class Solution {
    // 单词字母集合压成 bitmask 去重计数；每个谜题固定首字母 must，
    // 枚举剩余字母的所有子集 sub，累加 cnt[sub|must]，与 Python 枚举 combinations 等价。
    int getmask(String w) {
        int m = 0;
        for (char c : w.toCharArray()) m |= 1 << (c - 'a');
        return m;
    }
    public List<Integer> findNumOfValidWords(String[] words, String[] puzzles) {
        Map<Integer, Integer> cnt = new HashMap<>();
        for (String w : words) cnt.merge(getmask(w), 1, Integer::sum);
        List<Integer> res = new ArrayList<>();
        for (String p : puzzles) {
            int must = 1 << (p.charAt(0) - 'a');
            int mask = getmask(p) ^ must; // rest
            int total = 0, sub = mask;
            while (true) {
                total += cnt.getOrDefault(sub | must, 0);
                if (sub == 0) break;
                sub = (sub - 1) & mask;
            }
            res.add(total);
        }
        return res;
    }
}
