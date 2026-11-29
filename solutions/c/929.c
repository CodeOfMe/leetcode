// 929. Unique Email Addresses
#include "common.h"

// 用集合存去重后的有效邮箱地址数量
int numUniqueEmails(char** emails, int emailsSize) {
    // 用一组字符串模拟 set
    char** rec = (char**)malloc(sizeof(char*) * emailsSize);
    int rc = 0;
    for (int e = 0; e < emailsSize; e++) {
        char* email = emails[e];
        char local[128]; int li = 0;
        // local 部分：遇到 '+' 停止，忽略 '.'
        int i = 0;
        for (; email[i] && email[i] != '@'; i++) {
            if (email[i] == '+') break;
            if (email[i] != '.') local[li++] = email[i];
        }
        // domain 部分从 '@' 之后开始
        while (email[i] && email[i] != '@') i++;
        char domain[128]; int di = 0;
        if (email[i] == '@') for (i++; email[i]; i++) domain[di++] = email[i];
        domain[di] = 0;
        // 构造 local + '@' + domain
        char key[256];
        int k = 0;
        for (int t = 0; t < li; t++) key[k++] = local[t];
        key[k++] = '@';
        for (int t = 0; t < di; t++) key[k++] = domain[t];
        key[k] = 0;
        // 查重
        int found = 0;
        for (int r = 0; r < rc; r++) if (strcmp(rec[r], key) == 0) { found = 1; break; }
        if (!found) { rec[rc++] = strdup(key); }
    }
    for (int r = 0; r < rc; r++) free(rec[r]);
    free(rec);
    return rc;
}
