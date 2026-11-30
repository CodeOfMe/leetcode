// 224. Basic Calculator
import java.util.*;

class Solution {
    public int calculate(String s) {
        // 栈里既存数字也存操作符，用 int[]{isOp, val} 表示
        Deque<int[]> st = new ArrayDeque<>();

        int i = 0, num = 0, n = s.length();
        while (i < n) {
            int j = i;
            // 将连续的数字转换为整数并记录位置
            while (j < n && Character.isDigit(s.charAt(j))) {
                num = num * 10 + (s.charAt(j) - '0');
                j++;
            }

            if (i != j) {
                // 解析了一个数字：若栈非空且前一个字符不是 '('，则合并
                if (!st.isEmpty() && s.charAt(i - 1) != '(') {
                    int op = st.pop()[1];   // 操作符
                    int n1 = st.pop()[1];   // 左操作数
                    st.push(new int[]{0, op == '+' ? n1 + num : n1 - num});
                } else {
                    st.push(new int[]{0, num});
                }
                num = 0;
                j = j - 1;
            } else if (s.charAt(i) == '+' || s.charAt(i) == '-') {
                // 遇到加减号，直接压入栈中
                st.push(new int[]{1, s.charAt(i)});
            } else if (s.charAt(i) == ')' && st.size() > 1) {
                // 遇到右括号：弹出 右操作数 / 操作符 / 左操作数 进行计算
                int n2 = st.pop()[1];
                int op = st.pop()[1];
                int n1 = st.pop()[1];
                st.push(new int[]{0, op == '+' ? n1 + n2 : n1 - n2});
            }

            i = j + 1;
        }

        return st.pop()[1];   // 最终结果在栈顶
    }
}
