// 17. Letter Combinations of a Phone Number
#include "common.h"

// 逐位做笛卡尔积：res 初始为 [""]，每读一个数字把当前结果与各字母拼接（忠实还原 Python）
char** letterCombinations(char* digits, int* returnSize) {
    const char* map[] = {"", "", "abc", "def", "ghi", "jkl", "mno", "pqrs", "tuv", "wxyz"};
    int n = strlen(digits);
    // 结果字符串数组，最多 4^n（题面 n<=4，留足余量）
    int cap = 1 << (2 * n + 2);
    char** res = (char**)malloc(sizeof(char*) * cap);
    int cnt = 0;
    res[cnt++] = strdup("");  // 初始为 [""]
    for (int d = 0; d < n; d++) {
        const char* letters = map[digits[d] - '0'];
        int ll = strlen(letters);
        char** tmp = (char**)malloc(sizeof(char*) * cap);
        int tcnt = 0;
        for (int i = 0; i < cnt; i++) {
            for (int k = 0; k < ll; k++) {
                int len = strlen(res[i]);
                char* s = (char*)malloc(len + 2);
                strcpy(s, res[i]);
                s[len] = letters[k];
                s[len + 1] = '\0';
                tmp[tcnt++] = s;
                free(res[i]);
            }
        }
        free(res);
        res = tmp; cnt = tcnt;
    }
    if (n == 0) *returnSize = 0;  // 空输入返回空（等价 on any(res)）
    else *returnSize = cnt;
    return res;
}
