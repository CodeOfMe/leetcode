// 640. Solve the Equation
#include "common.h"

class Solution {
    // 计算表达式 s 中 x 的系数与常数项
    pair<int, int> calc(const string& eq) {
        int smX = 0, smNum = 0;
        bool add = true;        // 当前项符号
        long num = 0; bool hasNum = false;
        for (char ch : eq) {
            if (isdigit(ch)) { num = num * 10 + (ch - '0'); hasNum = true; }
            else if (ch == 'x') {
                if (hasNum) smX += add ? num : -num;
                else smX += add ? 1 : -1;
                num = 0; hasNum = false;
            } else { // '+' or '-'
                if (hasNum) smNum += add ? num : -num;
                num = 0; hasNum = false;
                add = (ch == '+');
            }
        }
        return {smX, smNum};
    }

public:
    string solveEquation(string equation) {
        int eqpos = (int)equation.find('=');
        auto [lX, lNum] = calc(equation.substr(0, eqpos));
        auto [rX, rNum] = calc(equation.substr(eqpos + 1));

        if (lX == rX)
            return lNum != rNum ? "No solution" : "Infinite solutions";
        // 方程保证整除，整除截断与 Python floor 结果一致
        return "x=" + to_string((lNum - rNum) / (rX - lX));
    }
};
