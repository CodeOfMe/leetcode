// 788. Rotated Digits
import java.util.*;
class Solution {
    // 统计 [1,N] 中旋转 180 度后变成不同有效数字的个数
    public int rotatedDigits(int N) {
        int res = 0;
        for (int i = 1; i <= N; i++) {
            String iStr = Integer.toString(i);
            StringBuilder tmp = new StringBuilder();
            boolean checkFlag = true;
            // 逐字符检查并旋转：3/4/7 不可旋转；0/1/8 不变；2<->5, 6<->9
            for (char c : iStr.toCharArray()) {
                if (c == '3' || c == '4' || c == '7') { checkFlag = false; break; }
                else if (c == '0' || c == '1' || c == '8') tmp.append(c);
                else if (c == '2') tmp.append('5');
                else if (c == '5') tmp.append('2');
                else if (c == '6') tmp.append('9');
                else if (c == '9') tmp.append('6');
            }
            // 全部可旋转且旋转后与原数字不同才计数
            if (checkFlag && !iStr.equals(tmp.toString())) res++;
        }
        return res;
    }
}
