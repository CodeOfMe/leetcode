// 241. Different Ways to Add Parentheses
#include "common.h"
class Solution {
public:
    // 根据操作符执行加/减/乘运算
    int calc(int l, char op, int r) {
        if (op == '+') return l + r;
        if (op == '-') return l - r;
        return l * r;
    }

    vector<int> diffWaysToCompute(string input) {
        // 如果输入是一个数字，直接返回该数字
        bool isNum = !input.empty();
        for (char c : input) {
            if (!isdigit(c)) { isNum = false; break; }
        }
        if (isNum) return {stoi(input)};

        vector<int> res;
        for (int i = 0; i < (int)input.size(); i++) {
            char op = input[i];
            if (op == '+' || op == '-' || op == '*') {
                // 分别递归计算左右子表达式的所有可能结果
                vector<int> l = diffWaysToCompute(input.substr(0, i));
                vector<int> r = diffWaysToCompute(input.substr(i + 1));
                // 将当前运算符应用到所有组合的结果中
                for (int j : l)
                    for (int k : r)
                        res.push_back(calc(j, op, k));
            }
        }
        return res;
    }
};
