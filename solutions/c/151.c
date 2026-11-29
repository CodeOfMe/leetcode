// 151. Reverse Words in a String
#include "common.h"

char* reverseWords(char* s) {
    // 使用 split() 将字符串按空白分割成单词列表，[::-1] 反转列表顺序
    // 最后使用 " ".join() 将单词列表重新组合成一个字符串，并用单个空格分隔
    int n = (int)strlen(s);
    int start[4096], len[4096], wc = 0;
    int i = 0;
    while (i < n) {
        while (i < n && s[i] == ' ') i++;   // 跳过多余空格
        if (i >= n) break;
        int b = i;
        while (i < n && s[i] != ' ') i++;   // 定位单词边界
        start[wc] = b;
        len[wc] = i - b;
        wc++;
    }

    char* out = malloc((size_t)n + 1);
    int p = 0;
    for (int j = wc - 1; j >= 0; j--) {     // 逆序输出各单词
        if (p > 0) out[p++] = ' ';
        for (int k = 0; k < len[j]; k++) out[p++] = s[start[j] + k];
    }
    out[p] = '\0';
    return out;
}
