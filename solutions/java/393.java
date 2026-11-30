// 393. UTF-8 Validation
import java.util.*;
class Solution {
    public boolean validUtf8(int[] data) {
        // 将整数转换为 8 位二进制字符串，反转后方便从原始顺序处理
        Deque<String> bytes = new ArrayDeque<>();
        for (int i = data.length - 1; i >= 0; i--) {
            String b = String.format("%8s", Integer.toBinaryString(data[i] & 0xFF)).replace(' ', '0');
            bytes.push(b);
        }

        while (!bytes.isEmpty()) {
            String seq = bytes.pop();

            // 单字节情况：以 '0' 开头的二进制串直接跳过
            if (seq.startsWith("0")) {
                continue;
            }
            // 两字节序列：前缀为 "110"
            else if (seq.startsWith("110")) {
                if (!rest(bytes, 1)) return false;
            }
            // 三字节序列：前缀为 "1110"
            else if (seq.startsWith("1110")) {
                if (!rest(bytes, 2)) return false;
            }
            // 四字节序列：前缀为 "11110"
            else if (seq.startsWith("11110")) {
                if (!rest(bytes, 3)) return false;
            }
            else {
                return false;
            }
        }
        return true;
    }

    // 检查剩余数据是否足够，且后续 i 个字节都是延续字节（以 "10" 开头）
    private boolean rest(Deque<String> bytes, int i) {
        if (bytes.size() < i) return false;
        for (int k = 0; k < i; k++) {
            String s = bytes.pop();
            if (!s.startsWith("10")) return false;
        }
        return true;
    }
}
