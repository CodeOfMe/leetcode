// 43. Multiply Strings
import java.util.*;
import java.math.BigInteger;
class Solution {
    public String multiply(String num1, String num2) {
        // Python 版用任意精度整数:把字符串转成整数相乘再转回字符串。
        // Java 用 BigInteger 忠实还原这一思路(避免 long 溢出)。
        BigInteger a = new BigInteger(num1);
        BigInteger b = new BigInteger(num2);
        return a.multiply(b).toString();
    }
}
