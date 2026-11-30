// 393. UTF-8 Validation
#include "common.h"

// 将整数转换为 8 位二进制字符串
static void to_bin8(int v, char* out) {
    for (int b = 7; b >= 0; b--) out[7 - b] = ((v >> b) & 1) ? '1' : '0';
    out[8] = '\0';
}

// 检查剩余数据是否足够，且后续 i 个字节都是延续字节（以 "10" 开头）
static bool rest(char bytes[][9], int* top, int i) {
    if (*top < i) return false;
    for (int k = 0; k < i; k++) {
        (*top)--;
        if (!(bytes[*top][0] == '1' && bytes[*top][1] == '0')) return false;
    }
    return true;
}

bool validUtf8(int* data, int dataSize) {
    // 将整数转换为 8 位二进制字符串，反转后方便从高位（原始顺序）开始处理
    char (*bytes)[9] = malloc(sizeof(char[9]) * dataSize);
    for (int i = 0; i < dataSize; i++) to_bin8(data[dataSize - 1 - i], bytes[i]);

    // top 作为栈顶指针，从后往前弹出等价于按原始顺序处理
    int top = dataSize;
    while (top > 0) {
        top--;
        char* seq = bytes[top];

        // 单字节情况：以 '0' 开头的二进制串直接跳过
        if (seq[0] == '0') {
            continue;
        }
        // 两字节序列：前缀为 "110"
        else if (seq[0] == '1' && seq[1] == '1' && seq[2] == '0') {
            if (!rest(bytes, &top, 1)) { free(bytes); return false; }
        }
        // 三字节序列：前缀为 "1110"
        else if (seq[0] == '1' && seq[1] == '1' && seq[2] == '1' && seq[3] == '0') {
            if (!rest(bytes, &top, 2)) { free(bytes); return false; }
        }
        // 四字节序列：前缀为 "11110"
        else if (seq[0] == '1' && seq[1] == '1' && seq[2] == '1' && seq[3] == '1' && seq[4] == '0') {
            if (!rest(bytes, &top, 3)) { free(bytes); return false; }
        }
        else {
            free(bytes);
            return false;
        }
    }
    free(bytes);
    return true;
}
