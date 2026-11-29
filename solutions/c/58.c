// 58. Length of Last Word
#include "common.h"

int lengthOfLastWord(char* s) {
    if (s == NULL || s[0] == '\0') return 0;
    int count = 0, prev_count = 0;
    for (int k = 0; s[k] != '\0'; k++) {
        if (count > 0) prev_count = count;
        if (s[k] == ' ') { count = 0; continue; }
        count += 1;
    }
    return count > 0 ? count : prev_count;
}
