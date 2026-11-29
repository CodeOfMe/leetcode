// 168. Excel Sheet Column Title
import java.util.*;

class Solution {
    // 将整数 n 转换为对应的 Excel 列标题（1->A, 26->Z, 27->AA ...）
    public String convertToTitle(int n) {
        StringBuilder result = new StringBuilder();
        // 当 n 大于 0 时持续转换
        while (n > 0) {
            if (n % 26 == 0) {
                // n 模 26 等于 0，当前位为 'Z'
                result.append('Z');
                n = (n / 26) - 1;
            } else {
                // 否则计算当前字符
                result.append((char) ((n % 26) + ('A' - 1)));
                n = n / 26;
            }
        }
        return result.reverse().toString(); // 反转得到正确列标题
    }
}
