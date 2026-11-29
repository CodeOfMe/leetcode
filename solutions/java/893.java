// 893. Groups of Special-Equivalent Strings
import java.util.*;
class Solution {
    public int numSpecialEquivGroups(String[] A) {
        Set<String> seen = new HashSet<>();          // 去重各组的规范键
        for (String s : A) {
            char[] even = new char[(s.length() + 1) / 2];
            char[] odd = new char[s.length() / 2];
            int e = 0, o = 0;
            for (int i = 0; i < s.length(); i += 2) even[e++] = s.charAt(i);  // 偶数位
            for (int i = 1; i < s.length(); i += 2) odd[o++] = s.charAt(i);   // 奇数位
            Arrays.sort(even);
            Arrays.sort(odd);
            seen.add(new String(even) + new String(odd));
        }
        return seen.size();
    }
}
