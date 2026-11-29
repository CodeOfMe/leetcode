// 171. Excel Sheet Column Number
import java.util.*;

class Solution {
    // 将 Excel 列标题转换为对应数字：'A'->1, 'Z'->26, 'AA'->27 ...
    // 正向遍历 res = res*26 + (char-'A'+1)，等价于 Python 按权重累加。
    public int titleToNumber(String s) {
        int res = 0;
        for (int i = 0; i < s.length(); i++)
            res = res * 26 + (s.charAt(i) - 'A' + 1);
        return res;
    }
}
