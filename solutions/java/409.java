// 409. Longest Palindrome
import java.util.*;

class Solution {
    public int longestPalindrome(String s) {
        Map<Character, Integer> cnt = new HashMap<>();
        for (char c : s.toCharArray()) cnt.merge(c, 1, Integer::sum);

        int even = 0;                       // 偶数次字符的总数
        List<Integer> oddBig = new ArrayList<>(); // 奇数次且大于 1 的次数
        int oddSmall = 0;                   // 只出现一次的字符个数
        for (int v : cnt.values()) {
            if (v % 2 == 0) even += v;
            else if (v > 1) oddBig.add(v);
            else oddSmall++;
        }

        int out = even;
        if (oddBig.size() == 1) {
            out += oddBig.get(0);
        } else {
            int sum = 0;
            for (int v : oddBig) sum += v;
            out += sum - oddBig.size() + 1;
            if (oddSmall == 0 && oddBig.isEmpty()) out -= 1;
        }
        return out;
    }
}
