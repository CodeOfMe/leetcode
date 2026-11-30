// 38. Count and Say
#include "common.h"
class Solution {
public:
    string countAndSay(int n) {
        // 初始字符串为 "1"，循环 n-1 次生成第 n 个序列
        string curr = "1";
        for (int i = 0; i < n - 1; i++) {
            string tmp;
            int cnt = 1;
            // 遍历当前字符串的每一个字符，做游程编码
            for (int j = 0; j < (int)curr.size(); j++) {
                if (j > 0 && curr[j - 1] == curr[j]) {
                    cnt += 1;
                } else if (j > 0) {
                    tmp += to_string(cnt);
                    tmp += curr[j - 1];
                    cnt = 1;
                }
                if (j == (int)curr.size() - 1) {
                    tmp += to_string(cnt);
                    tmp += curr[j];
                }
            }
            curr = tmp;
        }
        return curr;
    }
};
