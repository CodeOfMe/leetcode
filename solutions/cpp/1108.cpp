// 1108. IP 地址无效化
#include "common.h"
class Solution {
public:
    // 将IP地址中的点替换为"[.]"
    string defangIPaddr(string address) {
        string res;
        for (char c : address) {
            if (c == '.') res += "[.]";
            else res += c;
        }
        return res;
    }
};
