// 804. Unique Morse Code Words
#include "common.h"

// 把每个单词转成 Morse 码，用集合去重，返回不同编码数。
// 这里用字符串集合（简单线性查找数组）模拟 set。
int uniqueMorseRepresentations(char** words, int wordsSize) {
    const char* letters[26] = {
        ".-","-...","-.-.","-..",".","..-.","--.","....","..",".---",
        "-.-",".-..","--","-.","---",".--.","--.-",".-.","...","-",
        "..-","...-",".--","-..-","-.--","--.."
    };
    // 保存已见过的编码
    char** dic = (char**)malloc(sizeof(char*) * wordsSize);
    int dicSize = 0;
    for (int w = 0; w < wordsSize; w++) {
        char code[2048];
        int len = 0;
        for (int p = 0; words[w][p]; p++) {
            const char* mc = letters[words[w][p] - 'a'];
            for (int q = 0; mc[q]; q++) code[len++] = mc[q];
        }
        code[len] = '\0';
        // 查重
        int found = 0;
        for (int d = 0; d < dicSize; d++) {
            if (strcmp(dic[d], code) == 0) { found = 1; break; }
        }
        if (!found) dic[dicSize++] = strdup(code);
    }
    for (int d = 0; d < dicSize; d++) free(dic[d]);
    free(dic);
    return dicSize;
}
