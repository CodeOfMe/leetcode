// 981. Time Based Key-Value Store
#include "common.h"

// 每个 key 对应两个平行数组：times 存递增时间戳，vals 存对应的值。
// get 用二分查找定位最后一个 <= timestamp 的下标。
typedef struct {
    // 扁平哈希：key 到 数组下标 的映射（开放寻址，键+偏移）
    char*   keys[8192];
    int     ind[8192];   // -> store 槽位 +1，0 表示空
    // 每个 key 的存储：times/vals 各一段动态数组（容量与哈希表同，可容纳全部 key）
    int*    times[8192];
    int     tlen[8192];
    char**  vals[8192];
    int     cnt;         // 已用 store 槽位数
} TimeMap;

static unsigned int tm_hash(const char* s) {
    unsigned long long h = 1469598103934665603ULL;
    for (; *s; s++) { h ^= (unsigned char)*s; h *= 1099511628211ULL; }
    return (unsigned int)(h % 8192);
}

// 查找 key 对应的 store 槽位；create 为真时若不存在则新建
static int tm_find(TimeMap* obj, const char* key, int create) {
    unsigned int p = tm_hash(key);
    while (obj->ind[p] != 0) {
        if (strcmp(obj->keys[p], key) == 0) return obj->ind[p] - 1;
        p = (p + 1) % 8192;
    }
    if (!create) return -1;
    obj->keys[p] = strdup(key);
    obj->ind[p] = obj->cnt + 1;
    obj->times[obj->cnt] = NULL;
    obj->vals[obj->cnt] = NULL;
    obj->tlen[obj->cnt] = 0;
    return obj->cnt++;
}

TimeMap* timeMapCreate() {
    TimeMap* obj = (TimeMap*)malloc(sizeof(TimeMap));
    for (int i = 0; i < 8192; i++) obj->ind[i] = 0;
    obj->cnt = 0;
    return obj;
}

void timeMapSet(TimeMap* obj, char* key, char* value, int timestamp) {
    int s = tm_find(obj, key, 1);
    int len = obj->tlen[s];
    obj->times[s] = (int*)realloc(obj->times[s], sizeof(int) * (len + 1));
    obj->vals[s] = (char**)realloc(obj->vals[s], sizeof(char*) * (len + 1));
    obj->times[s][len] = timestamp;
    obj->vals[s][len] = strdup(value);
    obj->tlen[s] = len + 1;
}

char* timeMapGet(TimeMap* obj, char* key, int timestamp) {
    int s = tm_find(obj, key, 0);
    if (s == -1) return "";
    int len = obj->tlen[s];
    // 二分：找最后一个 times[i] <= timestamp 的下标
    int lo = 0, hi = len - 1, ans = -1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (obj->times[s][mid] <= timestamp) { ans = mid; lo = mid + 1; }
        else hi = mid - 1;
    }
    return ans >= 0 ? obj->vals[s][ans] : "";
}

void timeMapFree(TimeMap* obj) {
    for (int i = 0; i < 8192; i++) if (obj->ind[i]) free(obj->keys[i]);
    for (int i = 0; i < obj->cnt; i++) { free(obj->times[i]); free(obj->vals[i]); }
    free(obj);
}
