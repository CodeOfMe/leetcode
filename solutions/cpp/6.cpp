// 6. Zigzag Conversion
#include "common.h"
class Solution {
public:
    string convert(string s, int numRows) {
        int n = s.size();
        // 如果行数为 1 或大于等于字符串长度，则直接返回原字符串
        if (numRows == 1 || numRows >= n) return s;

        vector<string> res(numRows);  // res[r] 保存第 r 行的字符
        int row = 0, direction = -1;  // 行索引与方向
        for (char c : s) {
            res[row] += c;  // 将当前字符添加到对应行
            if (row == 0 || row == numRows - 1) direction *= -1;  // 到达顶/底行时反向
            row += direction;
        }
        string out;
        for (string& t : res) out += t;  // 将各行拼接成一个完整字符串
        return out;
    }
};
