// 830. Positions of Large Groups
import java.util.*;
class Solution {
    public List<List<Integer>> largeGroupPositions(String S) {
        List<List<Integer>> res = new ArrayList<>();
        int l = 0, r = 0;
        for (int i = 1; i < S.length(); i++) {
            if (S.charAt(i) == S.charAt(i - 1)) r++;
            else if (r - l >= 2) res.add(Arrays.asList(l, r)); // 此处 charAt(i)!=charAt(i-1) 必然成立
            if (S.charAt(i) != S.charAt(i - 1)) { l = r = i; } // 重置左右指针
        }
        return res;
    }
}
