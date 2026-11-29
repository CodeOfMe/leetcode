// 383. Ransom Note
#include "common.h"

// 统计 magazine 中每个字符的次数，逐个消耗 ransomNote 所需字符
bool canConstruct(char* ransomNote, char* magazine) {
    int cnt[256] = {0};
    for (int i = 0; magazine[i]; i++) cnt[(unsigned char)magazine[i]]++;
    for (int i = 0; ransomNote[i]; i++) {
        if (cnt[(unsigned char)ransomNote[i]] > 0) cnt[(unsigned char)ransomNote[i]]--;
        else return false;
    }
    return true;
}
