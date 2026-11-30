// 393. UTF-8 Validation
#include "common.h"
class Solution {
public:
    bool validUtf8(vector<int>& data) {
        // 将整数转换为 8 位二进制字符串，反转后方便从高位（原始顺序）开始处理
        vector<string> bytes;
        for (int seq : data) {
            string b(8, '0');
            for (int bit = 7; bit >= 0; bit--) b[7 - bit] = ((seq >> bit) & 1) ? '1' : '0';
            bytes.push_back(b);
        }
        reverse(bytes.begin(), bytes.end());

        // 检查剩余数据是否足够，且后续 i 个字节都是延续字节（以 "10" 开头）
        auto rest = [&](int i) -> bool {
            if ((int)bytes.size() < i) return false;
            for (int k = 0; k < i; k++) {
                string s = bytes.back();
                bytes.pop_back();
                if (!(s[0] == '1' && s[1] == '0')) return false;
            }
            return true;
        };

        while (!bytes.empty()) {
            string seq = bytes.back();
            bytes.pop_back();

            // 单字节情况：以 '0' 开头的二进制串直接跳过
            if (seq[0] == '0') {
                continue;
            }
            // 两字节序列：前缀为 "110"
            else if (seq.rfind("110", 0) == 0) {
                if (!rest(1)) return false;
            }
            // 三字节序列：前缀为 "1110"
            else if (seq.rfind("1110", 0) == 0) {
                if (!rest(2)) return false;
            }
            // 四字节序列：前缀为 "11110"
            else if (seq.rfind("11110", 0) == 0) {
                if (!rest(3)) return false;
            }
            else {
                return false;
            }
        }
        return true;
    }
};
