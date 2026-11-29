// 691. Stickers to Spell Word
#include "common.h"

// 带剪枝的深度优先搜索：逐字符处理 target，需要时尝试一张能覆盖当前字符的贴纸
static int cntTarget[26];
static int gRes;
static char** gStickers;
static int gStickSize;
static char* gTarget;
static int gTargetLen;

static void dfs(int* dic, int used, int i) {
    if (i == gTargetLen) {                 // target 处理完成，更新最小贴纸数
        if (used < gRes) gRes = used;
        return;
    }
    int ch = gTarget[i] - 'a';
    if (dic[ch] >= cntTarget[ch]) {       // 当前字符已被覆盖足够，跳过
        dfs(dic, used, i + 1);
    } else if (used < gRes - 1) {          // 仍有机会得到更优解才继续尝试
        for (int s = 0; s < gStickSize; s++) {
            if (strchr(gStickers[s], gTarget[i])) {  // 该贴纸能覆盖当前字符
                for (char* p = gStickers[s]; *p; p++) dic[*p - 'a']++;
                dfs(dic, used + 1, i + 1);
                for (char* p = gStickers[s]; *p; p++) dic[*p - 'a']--;  // 回溯
            }
        }
    }
}

int minStickers(char** stickers, int stickersSize, char* target) {
    gStickers = stickers; gStickSize = stickersSize;
    gTarget = target; gTargetLen = (int)strlen(target);
    for (int i = 0; i < 26; i++) cntTarget[i] = 0;
    for (char* p = target; *p; p++) cntTarget[*p - 'a']++;
    gRes = INT_MAX;
    int dic[26];
    for (int i = 0; i < 26; i++) dic[i] = 0;
    dfs(dic, 0, 0);
    return gRes == INT_MAX ? -1 : gRes;
}
