// 1096. Brace Expansion II
#include "common.h"

typedef struct { char **items; int len; } SList;

static char* cat2(const char* a, const char* b) {
    int la = (int)strlen(a), lb = (int)strlen(b);
    char* s = (char*)malloc(la + lb + 1);
    memcpy(s, a, la);
    memcpy(s + la, b, lb + 1);
    return s;
}

static int cmpStr(const void* a, const void* b) {
    return strcmp(*(const char* const*)a, *(const char* const*)b);
}

// 把两个字符串列表拼接成一个新列表（共享指针，不复制内容）
static SList join2(SList x, SList y) {
    SList r;
    r.len = x.len + y.len;
    r.items = (char**)malloc(sizeof(char*) * (r.len > 0 ? r.len : 1));
    int k = 0;
    for (int i = 0; i < x.len; i++) r.items[k++] = x.items[i];
    for (int i = 0; i < y.len; i++) r.items[k++] = y.items[i];
    return r;
}

char** braceExpansionII(char* expression, int* returnSize) {
    // res 为当前并列子串的集合列表，cur 为当前后缀集合，stack 保存外层快照
    SList res; res.items = NULL; res.len = 0;
    SList cur; cur.items = NULL; cur.len = 0;
    int n = (int)strlen(expression);
    // 每个 '{' 压入两个快照，栈大小按表达式长度预留
    SList* stack = (SList*)malloc(sizeof(SList) * (2 * n + 2));
    int top = 0;

    for (int i = 0; i < n; i++) {
        char v = expression[i];
        if (v == '{') {
            // 压入外层 res 与 cur，开始新的内层作用域
            stack[top++] = res;
            stack[top++] = cur;
            res.items = NULL; res.len = 0;
            cur.items = NULL; cur.len = 0;
        } else if (v == '}') {
            SList pre = stack[--top];
            SList preRes = stack[--top];
            SList combined = join2(res, cur);
            int cap = (pre.len > 0 ? combined.len * pre.len : combined.len);
            char** out = (char**)malloc(sizeof(char*) * (cap > 0 ? cap : 1));
            int k = 0;
            for (int c = 0; c < combined.len; c++) {
                if (pre.len == 0) {
                    out[k++] = cat2("", combined.items[c]);
                } else {
                    for (int p = 0; p < pre.len; p++)
                        out[k++] = cat2(pre.items[p], combined.items[c]);
                }
            }
            cur.items = out; cur.len = k;
            res = preRes;
        } else if (v == ',') {
            // 当前集合并入结果集，清空当前集合
            res = join2(res, cur);
            cur.items = NULL; cur.len = 0;
        } else {
            // 字母：cur = [c + v for c in cur or ['']]
            char vs[2] = { v, 0 };
            char** out = (char**)malloc(sizeof(char*) * (cur.len > 0 ? cur.len : 1));
            int k = 0;
            if (cur.len == 0) {
                out[k++] = cat2("", vs);
            } else {
                for (int c = 0; c < cur.len; c++)
                    out[k++] = cat2(cur.items[c], vs);
            }
            cur.items = out; cur.len = k;
        }
    }
    // 返回 res + cur 的去重排序结果
    SList all = join2(res, cur);
    qsort(all.items, all.len, sizeof(char*), cmpStr);
    char** out = (char**)malloc(sizeof(char*) * (all.len > 0 ? all.len : 1));
    int k = 0;
    for (int i = 0; i < all.len; i++) {
        if (i > 0 && strcmp(all.items[i], all.items[i - 1]) == 0) {
            free(all.items[i]);
        } else {
            out[k++] = all.items[i];
        }
    }
    free(stack);
    *returnSize = k;
    return out;
}
