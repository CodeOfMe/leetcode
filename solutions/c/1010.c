// 1010. Pairs of Songs With Total Durations Divisible by 60
#include "common.h"

// 计数配对：mod[k] 记录余数 k 的出现次数，mod[60] 复用为答案（对应 Python mod[-1]）
int numPairsDivisibleBy60(int* time, int timeSize) {
    int mod[61];
    for (int i = 0; i < 61; i++) mod[i] = 0;
    for (int i = 0; i < timeSize; i++) {
        int t = time[i];
        int r = t % 60;
        int need = (60 - r) % 60;
        mod[60] += mod[need];
        mod[r] += 1;
    }
    return mod[60];
}
