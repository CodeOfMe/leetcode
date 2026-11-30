// 443. String Compression
#include "common.h"

// 忠实还原 Python：用一个可增长的字符缓冲区 buf 模拟 Python 列表的 pop / 切片插入 / 追加。
// curr 当前字符，count 计数，i 索引。遇到不同字符时把 count 的各位数字插入到位置 i；
// 遇到相同字符则 pop 掉当前字符并累加 count；末尾相同字符则 pop 后追加 count+1 的数字。
// 最后把 buf 写回 chars 并返回压缩后的长度。
int compress(char* chars, int charsSize) {
    int cap = charsSize * 2 + 16;
    char* buf = (char*)malloc(cap);
    int len = charsSize;
    for (int i = 0; i < charsSize; i++) buf[i] = chars[i];

    char curr = buf[0];
    int count = 1;
    int i = 1;
    while (i < len) {
        if (buf[i] != curr) {
            // 遇到不同字符：处理当前字符和计数
            curr = buf[i];
            if (count > 1) {
                char tmp[16];
                int tn = (int)snprintf(tmp, sizeof(tmp), "%d", count);
                while (len + tn > cap) { cap *= 2; buf = (char*)realloc(buf, cap); }
                memmove(buf + i + tn, buf + i, len - i);  // 在位置 i 插入数字
                memcpy(buf + i, tmp, tn);
                len += tn;
                i += tn;  // 跳过已添加的计数字符
            }
        } else {
            // 继续累加相同字符的计数
            if (i == len - 1) {
                // 最后一个相同字符：pop 后追加 count+1 的数字并退出
                len -= 1;
                char tmp[16];
                int tn = (int)snprintf(tmp, sizeof(tmp), "%d", count + 1);
                while (len + tn > cap) { cap *= 2; buf = (char*)realloc(buf, cap); }
                memcpy(buf + len, tmp, tn);
                len += tn;
                break;
            }
            memmove(buf + i, buf + i + 1, len - i - 1);  // 移除当前字符
            len -= 1;
            count += 1;
        }
        i += 1;
    }

    for (int k = 0; k < len; k++) chars[k] = buf[k];
    free(buf);
    return len;
}
