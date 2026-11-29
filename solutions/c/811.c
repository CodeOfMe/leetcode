// 811. Subdomain Visit Count
#include "common.h"

// 统计每个域名及其所有父域（去掉前导点）的访问量。
// 返回字符串数组，每个形如 "count domain"。
static char* join_domains(char** parts, int start, int nparts) {
    int len = 0;
    for (int k = start; k < nparts; k++) len += (int)strlen(parts[k]) + 1;
    char* s = (char*)malloc(len + 1);
    s[0] = '\0';
    for (int k = start; k < nparts; k++) {
        if (k > start) strcat(s, ".");
        strcat(s, parts[k]);
    }
    return s;
}

char** subdomainVisits(char** cpdomains, int cpdomainsSize, int* returnSize) {
    // 用线性表存 (domain, count)，模拟 Python 的 Counter
    char* keys[1024];
    long long vals[1024];
    int nk = 0;

    for (int idx = 0; idx < cpdomainsSize; idx++) {
        char* cp = cpdomains[idx];
        // 解析 count
        long long count = 0;
        int p = 0;
        while (cp[p] >= '0' && cp[p] <= '9') { count = count * 10 + (cp[p] - '0'); p++; }
        // 把空格替换成点，再按点切分
        char* tmp = strdup(cp + p);
        for (int k = 0; tmp[k]; k++) if (tmp[k] == ' ') tmp[k] = '.';
        char* parts[64];
        int nparts = 0;
        char* tok = strtok(tmp, ".");
        while (tok) { parts[nparts++] = tok; tok = strtok(NULL, "."); }

        for (int i = 0; i < nparts; i++) {
            char* dom = join_domains(parts, i, nparts);
            int found = -1;
            for (int k = 0; k < nk; k++) if (strcmp(keys[k], dom) == 0) { found = k; break; }
            if (found >= 0) { vals[found] += count; free(dom); }
            else { keys[nk] = dom; vals[nk] = count; nk++; }
        }
        free(tmp);
    }

    char** res = (char**)malloc(sizeof(char*) * nk);
    for (int k = 0; k < nk; k++) {
        char cntbuf[32];
        sprintf(cntbuf, "%lld", vals[k]);
        int len = (int)strlen(cntbuf) + 1 + (int)strlen(keys[k]) + 1;
        char* s = (char*)malloc(len);
        sprintf(s, "%s %s", cntbuf, keys[k]);
        res[k] = s;
        free(keys[k]);
    }
    *returnSize = nk;
    return res;
}
