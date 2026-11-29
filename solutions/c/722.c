// 722. Remove Comments
#include "common.h"

char** removeComments(char** source, int sourceSize, int* returnSize) {
    // 初始化结果数组，块注释标志，当前行是否在注释中（续行）以及块注释开始位置
    char** res = (char**)malloc(sizeof(char*) * sourceSize);
    int rn = 0;
    bool block = false, cont = false;
    int blockStart = -1;

    // 当前缓存字符串（对应 Python 的 cache）
    int cap = 1024;
    char* cache = (char*)malloc(cap);
    int clen = 0;

    for (int li = 0; li < sourceSize; li++) {
        char* line = source[li];
        int ll = (int)strlen(line);
        if (!cont) clen = 0;  // 不在续行中则清空缓存

        for (int i = 0; i < ll; i++) {
            char c = line[i];
            if (!block) {  // 不在块注释中，将字符添加到缓存
                if (clen + 1 >= cap) { cap *= 2; cache = (char*)realloc(cache, cap); }
                cache[clen++] = c;
                cache[clen] = '\0';
            }

            // 缓存最后两个字符是 "//"：去掉注释部分并跳出本行
            if (clen >= 2 && cache[clen - 2] == '/' && cache[clen - 1] == '/') {
                clen -= 2;
                cache[clen] = '\0';
                break;
            } else if (clen >= 2 && cache[clen - 2] == '/' && cache[clen - 1] == '*') {
                // 找到块注释开始位置，更新缓存和块注释标志
                blockStart = i;
                clen -= 2;
                cache[clen] = '\0';
                block = true;
            } else if (i >= 1 && line[i - 1] == '*' && line[i] == '/' && blockStart < i - 1) {
                // 找到块注释结束符且起始位置已确定，结束块注释状态
                block = false;
            }
        }

        if (!block) {
            // 当前行没有在多行块注释中，若有内容则加入结果
            if (clen > 0) {
                res[rn] = (char*)malloc(clen + 1);
                memcpy(res[rn], cache, clen + 1);
                rn++;
            }
        } else {
            // 仍处于块注释中，保持状态并重置块注释开始位置
            cont = true;
            blockStart = -1;
        }
    }

    *returnSize = rn;
    free(cache);
    return res;
}
