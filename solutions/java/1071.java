// 1071. Greatest Common Divisor of Strings
import java.util.*;
class Solution {
    // 寻找两个字符串最大公约数的函数（忠实还原 Python 的递归逻辑）
    public String gcdOfStrings(String str1, String str2) {
        if (str1.length() == str2.length()) {
            // 长度相同：返回两者中相等的那个或空字符串
            return str1.equals(str2) ? str1 : "";
        }
        // 若 str1 比 str2 长，交换两者位置以便处理
        if (str1.length() > str2.length()) {
            String t = str1; str1 = str2; str2 = t;
        }
        // 检查前缀是否匹配，递归处理剩余部分；不匹配返回空字符串
        if (str1.substring(0, str2.length()).equals(str2))
            return gcdOfStrings(str1.substring(str2.length()), str2);
        return "";
    }
}
