// 528. Random Pick with Weight
#include "common.h"

// 保存权重前缀和对应的区间，pickIndex 在 [1, sum] 内取随机数并二分定位区间，
// 与 Python 的 ranges / 二分逻辑一致。
typedef struct {
    int* lo;   // 每个区间左端点
    int* hi;   // 每个区间右端点
    int len;   // 区间个数
    int mn;    // 随机下界 (=1)
    int mx;    // 随机上界 (=总权重)
} Solution;

Solution* solutionCreate(int* w, int wSize) {
    Solution* s = (Solution*)malloc(sizeof(Solution));
    s->len = wSize;
    s->lo = (int*)malloc(sizeof(int) * wSize);
    s->hi = (int*)malloc(sizeof(int) * wSize);
    int sm = 0;
    for (int i = 0; i < wSize; i++) {
        s->lo[i] = sm;
        s->hi[i] = sm + w[i];
        sm += w[i];
    }
    s->mn = 1;
    s->mx = sm;
    return s;
}

int solutionPickIndex(Solution* obj) {
    // random.randint(mn, mx) 是闭区间，等价 rand() 取模后平移
    int num = rand() % (obj->mx - obj->mn + 1) + obj->mn;
    int l = 0, r = obj->len - 1;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (obj->hi[mid] < num) {
            l = mid + 1;
        } else if (num <= obj->lo[mid]) {
            r = mid - 1;
        } else {
            return mid;
        }
    }
    return -1;
}

void solutionFree(Solution* obj) {
    free(obj->lo); free(obj->hi); free(obj);
}
