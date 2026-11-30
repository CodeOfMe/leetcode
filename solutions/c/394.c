// 394. Decode String
#include "common.h"

// 解码字符串的实现。使用栈来帮助处理嵌套的括号结构。
// 返回动态分配的解码结果字符串（LeetCode 约定不必 free）。
char* decodeString(char* s) {
    // 数字栈与字符串栈，分别对应 Python 里压入栈的 num 与 string
    int* num_stack = (int*)malloc(sizeof(int) * (strlen(s) + 1));
    char** str_stack = (char**)malloc(sizeof(char*) * (strlen(s) + 1));
    int sp = 0;

    int num = 0;
    // 当前累积的解码字符串，用可增长缓冲区表示
    size_t cap = strlen(s) + 1;
    char* string = (char*)malloc(cap);
    size_t slen = 0;
    string[0] = '\0';

    for (int i = 0; s[i] != '\0'; i++) {
        char c = s[i];
        // 遇到左括号时，将当前累积的数和字符串压入栈中，并重置它们
        if (c == '[') {
            str_stack[sp] = (char*)malloc(cap);
            strcpy(str_stack[sp], string);
            sp++;
            num_stack[sp] = num;
            sp++;
            num = 0;
            slen = 0;
            string[0] = '\0';
        }
        // 遇到右括号时，从栈中弹出上一个数和字符串，并更新当前的解码结果
        else if (c == ']') {
            sp--;
            int pre_num = num_stack[sp];
            sp--;
            char* pre_string = str_stack[sp];
            size_t pre_len = strlen(pre_string);
            // string = pre_string + pre_num * string
            size_t cur_len = slen;
            size_t need = pre_len + (size_t)pre_num * cur_len + 1;
            if (need > cap) {
                cap = need;
                string = (char*)realloc(string, cap);
            }
            // 先复制当前 string，再拼接
            char* tmp = (char*)malloc(cur_len + 1);
            memcpy(tmp, string, cur_len);
            tmp[cur_len] = '\0';
            strcpy(string, pre_string);
            slen = pre_len;
            for (int r = 0; r < pre_num; r++) {
                memcpy(string + slen, tmp, cur_len);
                slen += cur_len;
            }
            string[slen] = '\0';
            free(tmp);
            free(pre_string);
        }
        // 当前字符是数字时，构建数字
        else if (isdigit((unsigned char)c)) {
            num = num * 10 + (c - '0');
        }
        // 其他情况下直接拼接当前字符
        else {
            if (slen + 2 > cap) {
                cap = slen + 2;
                string = (char*)realloc(string, cap);
            }
            string[slen++] = c;
            string[slen] = '\0';
        }
    }

    for (int k = 0; k < sp; k++) free(str_stack[k]);
    free(num_stack);
    free(str_stack);
    return string;
}
