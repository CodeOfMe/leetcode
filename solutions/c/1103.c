// 1103. Distribute Candies
#include "common.h"

// 按 1,2,3... 依次发给每个人，糖果不够时全部发出
int* distributeCandies(int candies, int num_people, int* returnSize) {
    int* res = (int*)calloc(num_people, sizeof(int));
    *returnSize = num_people;
    int i = 0;
    while (candies > 0) {
        int give = candies < (i + 1) ? candies : (i + 1);
        res[i % num_people] += give;
        candies -= give;
        i += 1;
    }
    return res;
}
