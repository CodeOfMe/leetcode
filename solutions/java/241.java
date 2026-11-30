// 241. Different Ways to Add Parentheses
import java.util.*;
class Solution {
    // 根据操作符执行加/减/乘运算
    private int calc(int l, char op, int r) {
        if (op == '+') return l + r;
        if (op == '-') return l - r;
        return l * r;
    }

    public List<Integer> diffWaysToCompute(String input) {
        List<Integer> res = new ArrayList<>();
        // 如果输入是一个数字，直接返回该数字
        if (!input.isEmpty() && input.chars().allMatch(Character::isDigit)) {
            res.add(Integer.parseInt(input));
            return res;
        }

        for (int i = 0; i < input.length(); i++) {
            char op = input.charAt(i);
            if (op == '+' || op == '-' || op == '*') {
                // 分别递归计算左右子表达式的所有可能结果
                List<Integer> l = diffWaysToCompute(input.substring(0, i));
                List<Integer> r = diffWaysToCompute(input.substring(i + 1));
                // 将当前运算符应用到所有组合的结果中
                for (int j : l)
                    for (int k : r)
                        res.add(calc(j, op, k));
            }
        }
        return res;
    }
}
