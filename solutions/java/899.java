// 899. Orderly Queue
import java.util.*;
class Solution {
    public String orderlyQueue(String S, int K) {
        if (K > 1) {                              // K>1 可任意重排，排序即可
            char[] cs = S.toCharArray();
            Arrays.sort(cs);
            return new String(cs);
        }
        String res = S;                           // K==1：取所有旋转串最小值
        for (int i = 1; i < S.length(); i++) {
            String rot = S.substring(i) + S.substring(0, i);   // S[i:] + S[:i]
            if (rot.compareTo(res) < 0) res = rot;
        }
        return res;
    }
}
