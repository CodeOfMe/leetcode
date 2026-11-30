// 942. DI String Match
import java.util.*;
class Solution {
    public int[] diStringMatch(String S) {
        int l = 0, r = S.length();
        List<Integer> arr = new ArrayList<>();
        for (char s : S.toCharArray()) {
            if (s == 'I') arr.add(l++);
            else arr.add(r--);
        }
        arr.add(l);
        int[] res = new int[arr.size()];
        for (int i = 0; i < arr.size(); i++) res[i] = arr.get(i);
        return res;
    }
}
