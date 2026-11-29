// 819. Most Common Word
#include "common.h"

// 用正则 \w+ 提取单词（字母/数字），转小写后统计非禁用词的最高频词
static bool isWordChar(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
}

char *mostCommonWord(char *paragraph, char **banned, int bannedSize) {
    // 提取所有单词并转小写
    static char words[1001][64];
    int wcnt = 0;
    int n = (int)strlen(paragraph);
    int i = 0;
    while (i < n) {
        if (!isWordChar(paragraph[i])) { i++; continue; }
        int j = 0;
        while (i < n && isWordChar(paragraph[i])) {
            char c = paragraph[i];
            if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
            words[wcnt][j++] = c;
            i++;
        }
        words[wcnt][j] = '\0';
        wcnt++;
    }
    // 统计词频，跳过禁用词；mx0=最高频，mx1=对应词（并列时取后出现的）
    static char dic[1001][64];
    static int cnt[1001];
    int dcnt = 0;
    int mx0 = 0;
    char mx1[64] = "";
    for (int w = 0; w < wcnt; w++) {
        bool isBanned = false;
        for (int b = 0; b < bannedSize; b++)
            if (strcmp(words[w], banned[b]) == 0) { isBanned = true; break; }
        if (isBanned) continue;
        int idx = -1;
        for (int d = 0; d < dcnt; d++)
            if (strcmp(dic[d], words[w]) == 0) { idx = d; break; }
        if (idx == -1) { idx = dcnt; strcpy(dic[dcnt], words[w]); cnt[dcnt] = 0; dcnt++; }
        cnt[idx] += 1;
        if (cnt[idx] > mx0) mx0 = cnt[idx];
        if (mx0 == cnt[idx]) strcpy(mx1, dic[idx]);
    }
    char *res = (char*)malloc(strlen(mx1) + 1);
    strcpy(res, mx1);
    return res;
}
