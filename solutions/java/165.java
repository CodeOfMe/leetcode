// 165. Compare Version Numbers
import java.util.*;

class Solution {
    // 解析字符串中的数字部分和剩余部分，返回 [剩余部分(可能为null), Integer(可能为null)]
    private Object[] getNum(String s) {
        if (s == null || s.isEmpty()) {
            return new Object[]{null, null};
        }
        for (int i = 0; i < s.length(); i++) {
            if (s.charAt(i) == '.') {
                // 找到小数点，返回剩余部分和解析出的整数
                return new Object[]{s.substring(i + 1), Integer.parseInt(s.substring(0, i))};
            }
        }
        // 没有小数点，返回整个字符串转换后的整数
        return new Object[]{null, Integer.parseInt(s)};
    }

    public int compareVersion(String version1, String version2) {
        while (true) {
            Object[] r1 = getNum(version1);
            Object[] r2 = getNum(version2);
            version1 = (String) r1[0];
            Integer n1 = (Integer) r1[1];
            version2 = (String) r2[0];
            Integer n2 = (Integer) r2[1];

            // 两字符串均解析完毕且无数字部分，返回 0
            if (version1 == null && version2 == null && n1 == null && n2 == null) {
                return 0;
            }

            // version1 有非零数值且大于 version2 对应数值，或 version2 为空，返回 1
            if ((n1 != null && n1 > 0) && (n2 == null || n1 > n2)) {
                return 1;
            }

            // version2 有非零数值且大于 version1 对应数值，或 version1 为空，返回 -1
            if ((n2 != null && n2 > 0) && (n1 == null || n2 > n1)) {
                return -1;
            }
        }
    }
}
