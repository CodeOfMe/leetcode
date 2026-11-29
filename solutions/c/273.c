// 273. Integer to English Words
#include "common.h"

static const char* lessThan20[] = {"", "One", "Two", "Three", "Four", "Five", "Six", "Seven",
    "Eight", "Nine", "Ten", "Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen", "Sixteen",
    "Seventeen", "Eighteen", "Nineteen"};
static const char* tens[] = {"", "Ten", "Twenty", "Thirty", "Forty", "Fifty", "Sixty",
    "Seventy", "Eighty", "Ninety"};
static const char* thousands[] = {"", "Thousand", "Million", "Billion"};

// helper: 把 [0,999] 转成英文并带尾随空格
static void helper(int num, char* out) {
    if (num == 0) return;                 // 空字符串
    if (num < 20) {
        sprintf(out + strlen(out), "%s ", lessThan20[num]);
    } else if (num < 100) {
        sprintf(out + strlen(out), "%s ", tens[num / 10]);
        helper(num % 10, out);
    } else {
        sprintf(out + strlen(out), "%s Hundred ", lessThan20[num / 100]);
        helper(num % 100, out);
    }
}

char* numberToWords(int num) {
    if (num == 0) return strdup("Zero");
    char* res = (char*)calloc(256, 1);
    char part[256];
    for (int i = 0; i < 4; i++) {
        if (num % 1000) {
            part[0] = '\0';
            helper(num % 1000, part);
            // 把 "helper结果 + 单位词 + res" 拼到前面
            char tmp[512];
            sprintf(tmp, "%s%s %s", part, thousands[i], res);
            strcpy(res, tmp);
        }
        num /= 1000;
    }
    // strip 前后空白
    char* s = res;
    while (*s == ' ') s++;
    char* e = s + strlen(s);
    while (e > s && e[-1] == ' ') e--;
    *e = '\0';
    return strdup(s);
}
