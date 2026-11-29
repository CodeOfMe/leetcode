// 677. Map Sum Pairs
#include "common.h"

// 用一个键值数组保存 key->val；sum 时遍历所有 key 比较前缀。
typedef struct {
    char* keys[100];      // 已插入的键（最长 100 个）
    int   vals[100];      // 对应值
    int   len;            // 已插入数量
} MapSum;

MapSum* mapSumCreate() {
    MapSum* obj = (MapSum*)malloc(sizeof(MapSum));
    obj->len = 0;
    return obj;
}

void mapSumInsert(MapSum* obj, char* key, int val) {
    // 若已存在则覆盖，否则新增
    for (int i = 0; i < obj->len; i++) {
        if (strcmp(obj->keys[i], key) == 0) { obj->vals[i] = val; return; }
    }
    obj->keys[obj->len] = strdup(key);
    obj->vals[obj->len] = val;
    obj->len++;
}

int mapSumSum(MapSum* obj, char* prefix) {
    int pl = (int)strlen(prefix), sm = 0;
    for (int i = 0; i < obj->len; i++) {
        if (strncmp(obj->keys[i], prefix, pl) == 0) sm += obj->vals[i];
    }
    return sm;
}

void mapSumFree(MapSum* obj) {
    for (int i = 0; i < obj->len; i++) free(obj->keys[i]);
    free(obj);
}
