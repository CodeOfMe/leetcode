// 744. Find Smallest Letter Greater Than Target
import java.util.*;
class Solution {
    public char nextGreatestLetter(char[] letters, char target) {
        // 二分查找第一个严格大于 target 的字符（对应 Python 的 bisect_right），
        // 取模保证索引不越界（找不到时回绕到首字符）
        int lo = 0, hi = letters.length;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (letters[mid] <= target) lo = mid + 1; // 第一个 > target
            else hi = mid;
        }
        return letters[lo % letters.length];
    }
}
