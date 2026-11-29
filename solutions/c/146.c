// 146. LRU Cache
#include "common.h"

// 双向链表 + 开放寻址哈希表，忠实还原 Python 的 O(1) LRU 实现
#define LRU_HASH 65536

typedef struct _LRUNode {
    int key, val;
    struct _LRUNode* pre;
    struct _LRUNode* next;
} LRUNode;

typedef struct {
    int n;      // 缓存容量
    int cnt;    // 当前元素数
    LRUNode* head;
    LRUNode* tail;
    int mstate[LRU_HASH];   // 0 空, 1 占用, 2 删除(墓碑)
    int mk[LRU_HASH];
    LRUNode* mn[LRU_HASH];
} LRUCache;

static int hidx(int key) {
    unsigned h = (unsigned)key * 2654435761u;
    return (int)(h & (LRU_HASH - 1));
}

static int lruFind(LRUCache* o, int key) {
    int i = hidx(key);
    while (o->mstate[i]) {
        if (o->mstate[i] == 1 && o->mk[i] == key) return i;
        i = (i + 1) & (LRU_HASH - 1);
    }
    return -1;
}

static void lruSet(LRUCache* o, int key, LRUNode* nd) {
    int i = hidx(key), firstDel = -1;
    while (o->mstate[i]) {
        if (o->mstate[i] == 2 && firstDel < 0) firstDel = i;
        i = (i + 1) & (LRU_HASH - 1);
    }
    if (firstDel >= 0) i = firstDel;
    o->mstate[i] = 1; o->mk[i] = key; o->mn[i] = nd;
}

static void lruErase(LRUCache* o, int key) {
    int i = lruFind(o, key);
    if (i >= 0) { o->mstate[i] = 2; o->mn[i] = NULL; }
}

static void lruUnlink(LRUNode* n) {
    n->pre->next = n->next;
    n->next->pre = n->pre;
}

static void lruAddTail(LRUCache* o, LRUNode* n) {
    n->pre = o->tail->pre;
    n->next = o->tail;
    o->tail->pre->next = n;
    o->tail->pre = n;
}

LRUCache* lRUCacheCreate(int capacity) {
    LRUCache* obj = malloc(sizeof(LRUCache));
    obj->n = capacity; obj->cnt = 0;
    obj->head = malloc(sizeof(LRUNode));
    obj->tail = malloc(sizeof(LRUNode));
    obj->head->pre = NULL; obj->head->next = obj->tail;
    obj->tail->pre = obj->head; obj->tail->next = NULL;
    memset(obj->mstate, 0, sizeof(obj->mstate));
    memset(obj->mk, 0, sizeof(obj->mk));
    memset(obj->mn, 0, sizeof(obj->mn));
    return obj;
}

int lRUCacheGet(LRUCache* obj, int key) {
    int i = lruFind(obj, key);
    if (i < 0) return -1;
    LRUNode* nd = obj->mn[i];
    lruUnlink(nd);
    lruAddTail(obj, nd);
    return nd->val;
}

void lRUCachePut(LRUCache* obj, int key, int value) {
    int i = lruFind(obj, key);
    if (i >= 0) {
        LRUNode* old = obj->mn[i];
        lruUnlink(old);
        lruErase(obj, key);
        free(old);
        obj->cnt--;
    }
    LRUNode* nd = malloc(sizeof(LRUNode));
    nd->key = key; nd->val = value;
    lruAddTail(obj, nd);
    lruSet(obj, key, nd);
    obj->cnt++;
    if (obj->cnt > obj->n) {
        LRUNode* front = obj->head->next;
        lruUnlink(front);
        lruErase(obj, front->key);
        free(front);
        obj->cnt--;
    }
}

void lRUCacheFree(LRUCache* obj) {
    LRUNode* c = obj->head->next;
    while (c != obj->tail) {
        LRUNode* nx = c->next;
        free(c);
        c = nx;
    }
    free(obj->head);
    free(obj->tail);
    free(obj);
}
