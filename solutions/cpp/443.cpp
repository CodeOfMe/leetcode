// 443. String Compression
#include "common.h"

// 忠实还原 Python：用 vector<char> 模拟列表的 erase / insert / 追加。
// 遇到不同字符时把 count 的各位数字插入到位置 i；遇到相同字符则 erase 当前字符并累加 count；
// 末尾相同字符则 erase 后追加 count+1 的数字。最后写回 chars 并返回压缩后的长度。
class Solution {
public:
    int compress(vector<char>& chars) {
        vector<char> buf(chars.begin(), chars.end());
        char curr = buf[0];
        int count = 1, i = 1;
        while (i < (int)buf.size()) {
            if (buf[i] != curr) {
                curr = buf[i];
                if (count > 1) {
                    string d = to_string(count);
                    buf.insert(buf.begin() + i, d.begin(), d.end());  // 在位置 i 插入数字
                    i += (int)d.size();  // 跳过已添加的计数字符
                }
            } else {
                if (i == (int)buf.size() - 1) {
                    buf.erase(buf.begin() + i);  // 移除最后一个相同字符
                    string d = to_string(count + 1);
                    buf.insert(buf.end(), d.begin(), d.end());  // 追加数字
                    break;
                }
                buf.erase(buf.begin() + i);  // 移除当前字符
                count += 1;
            }
            i += 1;
        }
        chars = buf;
        return (int)buf.size();
    }
};
