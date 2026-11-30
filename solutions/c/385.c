// 385. Mini Parser
#include "common.h"

// 单文件归档里自行定义最小 NestedInteger：要么是整数，要么是一个子列表（存指针共享引用）。
typedef struct NestedInteger {
    bool isInteger;
    int num;
    int cnt;
    int cap;
    struct NestedInteger** list;
} NestedInteger;

static NestedInteger* niCreate(void) {
    NestedInteger* n = (NestedInteger*)malloc(sizeof(NestedInteger));
    n->isInteger = false; n->num = 0; n->cnt = 0; n->cap = 0; n->list = NULL;
    return n;
}
static NestedInteger* niCreateInt(int v) {
    NestedInteger* n = niCreate();
    n->isInteger = true; n->num = v;
    return n;
}
static void niAdd(NestedInteger* parent, NestedInteger* child) {
    if (parent->cnt == parent->cap) {
        parent->cap = parent->cap ? parent->cap * 2 : 4;
        parent->list = (NestedInteger**)realloc(parent->list, sizeof(NestedInteger*) * parent->cap);
    }
    parent->list[parent->cnt++] = child;
}

// 栈式解析：数字累加，逗号把数字加到栈顶，'[' 压入新元素（且先挂到父元素），
// ']' 收尾并把栈顶弹出作为结果的一部分。
NestedInteger* deserialize(char* s) {
    int len = (int)strlen(s);
    NestedInteger** stack = (NestedInteger**)malloc(sizeof(NestedInteger*) * (len + 1));
    int top = 0;
    char* num = (char*)malloc(len + 1);
    int nlen = 0; num[0] = '\0';
    NestedInteger* last = NULL;

    for (int idx = 0; s[idx]; idx++) {
        char c = s[idx];
        if (isdigit((unsigned char)c) || c == '-') {
            num[nlen++] = c; num[nlen] = '\0';
        } else if (c == ',' && nlen > 0) {
            niAdd(stack[top - 1], niCreateInt(atoi(num)));
            nlen = 0; num[0] = '\0';
        } else if (c == '[') {
            NestedInteger* elem = niCreate();
            if (top > 0) niAdd(stack[top - 1], elem);
            stack[top++] = elem;
        } else if (c == ']') {
            if (nlen > 0) {
                niAdd(stack[top - 1], niCreateInt(atoi(num)));
                nlen = 0; num[0] = '\0';
            }
            last = stack[--top];
        }
    }
    free(stack); free(num);
    if (last) return last;
    return niCreateInt(atoi(num));
}
