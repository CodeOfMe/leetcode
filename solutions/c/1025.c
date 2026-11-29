// 1025. Divisor Game
#include "common.h"

// 判断 N 是否为偶数：偶数先手必胜，奇数必败。
bool divisorGame(int N) {
    return N % 2 == 0;
}
