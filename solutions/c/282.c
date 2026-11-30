// 282. Expression Add Operators
#include "common.h"

// 每个表达式串 s 唯一确定其 (val,cur,coeff)，且从同一前缀扩展出的子串互不相同，
// 因此 Python 里「状态集合」的去重在此可不实现，直接维护一个状态数组即可。
// BFS：逐个字符扩展，对每个旧状态分别尝试 + - * 与拼接，最终取 val==target 的表达式。
typedef struct { char* s; long long val, cur, coeff; } State;

char** addOperators(char* num, int target, int* returnSize) {
    int len = (int)strlen(num);
    // 初始状态集合 {("", 0, 0, 1)}
    State* cur = (State*)malloc(sizeof(State));
    int curN = 1;
    cur[0].s = (char*)malloc(1); cur[0].s[0] = '\0';
    cur[0].val = 0; cur[0].cur = 0; cur[0].coeff = 1;

    for (int i = 0; i < len; i++) {
        int c = num[i] - '0';
        int cap = curN * 4 + 1;
        State* nxt = (State*)malloc(sizeof(State) * cap);
        int nxtN = 0;
        for (int k = 0; k < curN; k++) {
            char* s = cur[k].s; long long val = cur[k].val, curv = cur[k].cur, coeff = cur[k].coeff;
            int sl = (int)strlen(s);
            if (i) {  // 非首字符：先考虑插入 + - *
                State a; a.val = val + c; a.cur = c; a.coeff = 1;
                a.s = (char*)malloc(sl + 3); strcpy(a.s, s); a.s[sl]='+'; a.s[sl+1]=(char)('0'+c); a.s[sl+2]='\0';
                nxt[nxtN++] = a;
                State b; b.val = val - c; b.cur = c; b.coeff = -1;
                b.s = (char*)malloc(sl + 3); strcpy(b.s, s); b.s[sl]='-'; b.s[sl+1]=(char)('0'+c); b.s[sl+2]='\0';
                nxt[nxtN++] = b;
                State d; d.val = val + curv * coeff * (c - 1); d.cur = c; d.coeff = curv * coeff;
                d.s = (char*)malloc(sl + 3); strcpy(d.s, s); d.s[sl]='*'; d.s[sl+1]=(char)('0'+c); d.s[sl+2]='\0';
                nxt[nxtN++] = d;
            }
            // 处理前导零：若当前数值 cur 为 0 且串尾是 '0'，停止继续拼接
            if (sl && s[sl - 1] == '0' && curv == 0) { free(s); continue; }
            long long pre = curv;
            long long nc = curv * 10 + c;
            State e; e.val = val + coeff * (nc - pre); e.cur = nc; e.coeff = coeff;
            e.s = (char*)malloc(sl + 2); strcpy(e.s, s); e.s[sl]=(char)('0'+c); e.s[sl+1]='\0';
            nxt[nxtN++] = e;
            free(s);
        }
        free(cur); cur = nxt; curN = nxtN;
    }

    // 收集 val==target 的表达式
    int cnt = 0;
    for (int k = 0; k < curN; k++) if (cur[k].val == (long long)target) cnt++;
    char** res = (char**)malloc(sizeof(char*) * (cnt > 0 ? cnt : 1));
    int idx = 0;
    for (int k = 0; k < curN; k++) {
        if (cur[k].val == (long long)target) {
            res[idx++] = cur[k].s;   // 交给平台，无需 free
        } else {
            free(cur[k].s);          // 中间结果，释放
        }
    }
    free(cur);
    *returnSize = cnt;
    return res;
}
