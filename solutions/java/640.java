// 640. Solve the Equation
import java.util.*;

class Solution {
    // 计算表达式 eq 中 x 的系数与常数项，返回 int[]{x系数, 常数项}
    private int[] calc(String eq) {
        int smX = 0, smNum = 0;
        boolean add = true;        // 当前项符号
        long num = 0; boolean hasNum = false;
        for (char ch : eq.toCharArray()) {
            if (ch >= '0' && ch <= '9') { num = num * 10 + (ch - '0'); hasNum = true; }
            else if (ch == 'x') {
                if (hasNum) smX += add ? num : -num;
                else smX += add ? 1 : -1;
                num = 0; hasNum = false;
            } else { // '+' 或 '-'
                if (hasNum) smNum += add ? num : -num;
                num = 0; hasNum = false;
                add = (ch == '+');
            }
        }
        return new int[]{smX, smNum};
    }

    public String solveEquation(String equation) {
        int eqpos = equation.indexOf('=');
        int[] left = calc(equation.substring(0, eqpos));
        int[] right = calc(equation.substring(eqpos + 1));
        int lX = left[0], lNum = left[1], rX = right[0], rNum = right[1];

        if (lX == rX)
            return lNum != rNum ? "No solution" : "Infinite solutions";
        // 方程保证整除，整除截断与 Python floor 结果一致
        return "x=" + ((lNum - rNum) / (rX - lX));
    }
}
