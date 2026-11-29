// 718. Maximum Length of Repeated Subarray
#include "common.h"
class Solution {
public:
    // 忠实还原 Python 的字符串匹配思路：A 用分隔符 X 包裹，逐步把 B 拼进 sub，
    // 若 sub 是 A 的子串则匹配长度加一，否则去掉最旧的一个元素。
    int findLength(vector<int>& A, vector<int>& B) {
        string sa = "X";
        for (int x : A) sa += to_string(x) + "X";

        string sub = "X";
        int res = 0;
        for (int x : B) {
            sub += to_string(x) + "X";
            if (sa.find(sub) != string::npos) {
                res += 1;
            } else {
                // 去掉最旧的一个元素：从 sub[1:] 中第一个 X 处截取
                size_t pos = sub.find('X', 1);
                sub = sub.substr(pos);
            }
        }
        return res;
    }
};
