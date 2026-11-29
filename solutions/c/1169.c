// 1169. Invalid Transactions
#include "common.h"

// 交易字符串 "name,time,amount,city"。非法条件：金额 > 1000，或与同名其它交易时间差 <=60 且城市不同。
// 仿 Python：按时间排序后处理，维护每个 name 的历史索引列表，倒序回看近 60 分钟。
static char* dup(const char* s) { int n = (int)strlen(s) + 1; char* r = (char*)malloc(n); memcpy(r, s, n); return r; }

static char* join4(const char* name, const char* t, const char* a, const char* c) {
    int n = (int)(strlen(name) + strlen(t) + strlen(a) + strlen(c) + 4);
    char* r = (char*)malloc(n);
    snprintf(r, n, "%s,%s,%s,%s", name, t, a, c);
    return r;
}

static int contains(char** arr, int n, const char* s) {
    for (int i = 0; i < n; i++) if (strcmp(arr[i], s) == 0) return 1;
    return 0;
}

char** invalidTransactions(char** transactions, int transactionsSize, int* returnSize) {
    // 逐笔拆出 4 个字段（保留字符串形式以便拼回结果）
    char** nameS = (char**)malloc(sizeof(char*) * transactionsSize);
    char** timeS = (char**)malloc(sizeof(char*) * transactionsSize);
    char** amtS  = (char**)malloc(sizeof(char*) * transactionsSize);
    char** cityS = (char**)malloc(sizeof(char*) * transactionsSize);
    for (int i = 0; i < transactionsSize; i++) {
        char* tmp = dup(transactions[i]);
        nameS[i] = strtok(tmp, ",");
        timeS[i] = strtok(NULL, ",");
        amtS[i]  = strtok(NULL, ",");
        cityS[i] = strtok(NULL, ",");
    }
    // 按时间排序索引（对应 sorted by int(x[1])）
    int* order = (int*)malloc(sizeof(int) * transactionsSize);
    for (int i = 0; i < transactionsSize; i++) order[i] = i;
    for (int i = 0; i < transactionsSize; i++)
        for (int j = i + 1; j < transactionsSize; j++)
            if (atoi(timeS[order[i]]) > atoi(timeS[order[j]])) { int t = order[i]; order[i] = order[j]; order[j] = t; }

    char** ret = (char**)malloc(sizeof(char*) * transactionsSize * 2);
    int rc = 0;

    // 每个 name 对应一组已处理交易索引
    char** names = (char**)malloc(sizeof(char*) * transactionsSize);
    int** lastIdx = (int**)malloc(sizeof(int*) * transactionsSize);
    int* lastCnt = (int*)calloc(transactionsSize, sizeof(int));
    int nameN = 0;

    for (int oi = 0; oi < transactionsSize; oi++) {
        int idx = order[oi];
        char* nm = nameS[idx]; int tm = atoi(timeS[idx]); char* ct = cityS[idx];
        if (atoi(amtS[idx]) > 1000) {
            char* s = join4(nm, timeS[idx], amtS[idx], ct);
            if (!contains(ret, rc, s)) ret[rc++] = s; else free(s);
        }
        int ni = -1;
        for (int k = 0; k < nameN; k++) if (strcmp(names[k], nm) == 0) { ni = k; break; }
        if (ni >= 0) {
            for (int t = lastCnt[ni] - 1; t >= 0; t--) {
                int j = lastIdx[ni][t];
                if (tm - atoi(timeS[j]) > 60) break;
                if (strcmp(ct, cityS[j]) != 0) {
                    char* s1 = join4(nm, timeS[j], amtS[j], cityS[j]);
                    if (!contains(ret, rc, s1)) ret[rc++] = s1; else free(s1);
                    char* s2 = join4(nm, timeS[idx], amtS[idx], ct);
                    if (!contains(ret, rc, s2)) ret[rc++] = s2; else free(s2);
                }
            }
            lastIdx[ni] = (int*)realloc(lastIdx[ni], sizeof(int) * (lastCnt[ni] + 1));
            lastIdx[ni][lastCnt[ni]++] = idx;
        } else {
            names[nameN] = dup(nm);
            lastIdx[nameN] = (int*)malloc(sizeof(int));
            lastIdx[nameN][0] = idx;
            lastCnt[nameN] = 1;
            nameN++;
        }
    }
    free(order); free(names); free(lastIdx); free(lastCnt);
    free(nameS); free(timeS); free(amtS); free(cityS);
    *returnSize = rc;
    return ret;
}
