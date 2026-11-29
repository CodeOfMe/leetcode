// 567. Permutation in String
import java.util.*;
class Solution {
    // 滑动窗口：cnt 记录窗口与 s1 的字符频率差，全为 0 即 s1 是某窗口排列
    public boolean checkInclusion(String s1, String s2) {
        int n1 = s1.length(), n2 = s2.length();
        if (n1 > n2) return false; // s1 比 s2 长，不可能
        int[] cnt = new int[26];
        int nonzero = 0; // 非零计数项个数
        // 预处理初始窗口 [0, n1)
        for (int i = 0; i < n1; i++) {
            int a = s1.charAt(i) - 'a', b = s2.charAt(i) - 'a';
            if (cnt[a] == 0) nonzero++;
            cnt[a]++;
            if (cnt[a] == 0) nonzero--;
            if (cnt[b] == 0) nonzero++;
            cnt[b]--;
            if (cnt[b] == 0) nonzero--;
        }
        // 滑动窗口检查
        int i = 0;
        for (int j = n1; j < n2; j++) {
            if (nonzero == 0) return true; // 频率一致，找到排列
            int in = s2.charAt(j) - 'a', out = s2.charAt(i) - 'a';
            if (cnt[in] == 0) nonzero++;
            cnt[in]--;
            if (cnt[in] == 0) nonzero--;
            if (cnt[out] == 0) nonzero++;
            cnt[out]++;
            if (cnt[out] == 0) nonzero--;
            i++;
        }
        return nonzero == 0; // 检查最后窗口
    }
}
