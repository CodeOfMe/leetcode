// 591. Tag Value Validator
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdio.h>

static const char* CDATA_BEGIN = "![CDATA[";
static const char* CDATA_END = "]]>";

// 判断 tag 是否有效：长度 1..9 且仅含大写字母
static bool valid_tag(const char* tag) {
    int len = (int)strlen(tag);
    if (len < 1 || len > 9) return false;
    for (int i = 0; i < len; i++) {
        if (!(tag[i] >= 'A' && tag[i] <= 'Z')) return false;
    }
    return true;
}

// 收集从索引 i 开始的标签内容到 out（需容量足够）；遇到 '>' 结束，否则返回 false
static bool collect_tag(const char* S, int i, char* out) {
    int n = (int)strlen(S);
    int j = i;
    for (; j < n; j++) {
        if (S[j] == '>') break;
    }
    if (j == n) return false;  // 未遇到 '>'
    int len = j - (i + 1);
    if (len < 0) len = 0;
    memcpy(out, S + i + 1, len);
    out[len] = '\0';
    return true;
}

bool isValid(char* s) {
    // 检查输入格式
    if (s == NULL || s[0] == '\0' || s[0] != '<') return false;

    char tag[64];
    if (!collect_tag(s, 0, tag)) return false;

    // 必须以 <tag> 开头、</tag> 结尾，且外层标签合法
    char open[128], close[128];
    snprintf(open, sizeof open, "<%s>", tag);
    snprintf(close, sizeof close, "</%s>", tag);
    int tlen = (int)strlen(tag);
    int slen = (int)strlen(s);
    if (strncmp(s, open, strlen(open)) != 0) return false;
    if (slen < (int)strlen(close) || strcmp(s + slen - strlen(close), close) != 0) return false;
    if (!valid_tag(tag)) return false;

    // 去除已验证的起始和结束标签
    int start = tlen + 2;
    int remaining = slen - start - (tlen + 3);
    char* S;
    if (remaining < 0) remaining = 0;
    S = (char*)malloc((size_t)remaining + 1);
    memcpy(S, s + start, (size_t)remaining);
    S[remaining] = '\0';

    int i = 0;
    char* stack[64];
    int sp = 0;
    int nS = (int)strlen(S);
    while (i < nS) {
        if (S[i] == '<') {
            if (!collect_tag(S, i, tag)) { free(S); return false; }
            if (strncmp(tag, CDATA_BEGIN, strlen(CDATA_BEGIN)) == 0) {
                // 检查 CDATA 区段
                while (i < nS && strncmp(S + i, CDATA_END, 3) != 0) i++;
                if (i >= nS || strncmp(S + i, CDATA_END, 3) != 0) { free(S); return false; }
                i += 2;
            } else if (tag[0] == '/') {
                // 检查结束标签
                char* t = tag + 1;
                if (!valid_tag(t) || sp == 0 || strcmp(stack[sp - 1], t) != 0) { free(S); return false; }
                sp--;
            } else {
                // 添加新的开始标签
                if (!valid_tag(tag)) { free(S); return false; }
                stack[sp++] = strdup(tag);
            }
        }
        i++;
    }
    for (int k = 0; k < sp; k++) free(stack[k]);
    free(S);
    return sp == 0;  // 栈为空表示所有标签都正确闭合
}
