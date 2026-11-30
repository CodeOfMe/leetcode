// 460. LFU Cache
#include "common.h"

// 双向链表 + 两张开放寻址哈希表(Nodes: key->node, freqLast: freq->tail)，
// 忠实还原 Python 的 O(1) LFU 实现。
#define LFU_HASH 65536

typedef struct _Node {
    int key, val, freq;
    struct _Node* next;
    struct _Node* pre;
} Node;

typedef struct {
    int max;        // 最大容量
    int cache;      // 当前元素数
    Node* head;     // 头哨兵
    Node* tail;     // 尾哨兵
    // Nodes: key -> Node*
    int nState[LFU_HASH];
    int nKey[LFU_HASH];
    Node* nVal[LFU_HASH];
    // freqLast: freq -> Node*
    int fState[LFU_HASH];
    int fKey[LFU_HASH];
    Node* fVal[LFU_HASH];
} LFUCache;

static int hidx(int k) {
    unsigned h = (unsigned)k * 2654435761u;
    return (int)(h & (LFU_HASH - 1));
}

static int mapFind(int* st, int* ks, int k) {
    int i = hidx(k);
    while (st[i]) {
        if (st[i] == 1 && ks[i] == k) return i;
        i = (i + 1) & (LFU_HASH - 1);
    }
    return -1;
}

static void mapSet(int* st, int* ks, Node** vs, int k, Node* v) {
    int i = hidx(k), firstDel = -1;
    while (st[i]) {
        if (st[i] == 2 && firstDel < 0) firstDel = i;
        i = (i + 1) & (LFU_HASH - 1);
    }
    if (firstDel >= 0) i = firstDel;
    st[i] = 1; ks[i] = k; vs[i] = v;
}

static void mapErase(int* st, int* ks, Node** vs, int k) {
    (void)ks; (void)vs;
    int i = hidx(k);
    while (st[i]) {
        if (st[i] == 1 && ks[i] == k) { st[i] = 2; vs[i] = NULL; return; }
        i = (i + 1) & (LFU_HASH - 1);
    }
}

static Node* freqLastGet(LFUCache* o, int f) {
    int i = mapFind(o->fState, o->fKey, f);
    return i < 0 ? NULL : o->fVal[i];
}

// 更新节点频次并调整链表结构
static void changeFreq(LFUCache* o, Node* node) {
    int f = node->freq;
    Node* fl = freqLastGet(o, f);
    if (fl == node) {
        if (node->pre->freq == f) {
            mapSet(o->fState, o->fKey, o->fVal, f, node->pre);
        } else {
            mapErase(o->fState, o->fKey, o->fVal, f);
        }
    }
    Node* fl1 = freqLastGet(o, f + 1);
    Node* flf = freqLastGet(o, f);
    if (fl1) {
        node->pre->next = node->next;
        node->next->pre = node->pre;
        node->pre = fl1;
        node->next = node->pre->next;
    } else if (flf) {
        node->pre->next = node->next;
        node->next->pre = node->pre;
        node->pre = flf;
        node->next = node->pre->next;
    }
    node->pre->next = node;
    node->next->pre = node;
    mapSet(o->fState, o->fKey, o->fVal, f + 1, node);
    node->freq += 1;
}

// 移除最不常用的节点(头节点后继)
static void removeFirst(LFUCache* o) {
    Node* node = o->head->next;
    int f = node->freq;
    node->pre->next = node->next;
    node->next->pre = node->pre;
    mapErase(o->nState, o->nKey, o->nVal, node->key);
    if (freqLastGet(o, f) == node) {
        mapErase(o->fState, o->fKey, o->fVal, f);
    }
    o->cache -= 1;
    free(node);
}

LFUCache* lFUCacheCreate(int capacity) {
    LFUCache* obj = (LFUCache*)malloc(sizeof(LFUCache));
    obj->max = capacity; obj->cache = 0;
    obj->head = (Node*)malloc(sizeof(Node));
    obj->tail = (Node*)malloc(sizeof(Node));
    obj->head->pre = NULL; obj->head->next = obj->tail;
    obj->tail->pre = obj->head; obj->tail->next = NULL;
    memset(obj->nState, 0, sizeof(obj->nState));
    memset(obj->nKey, 0, sizeof(obj->nKey));
    memset(obj->nVal, 0, sizeof(obj->nVal));
    memset(obj->fState, 0, sizeof(obj->fState));
    memset(obj->fKey, 0, sizeof(obj->fKey));
    memset(obj->fVal, 0, sizeof(obj->fVal));
    return obj;
}

int lFUCacheGet(LFUCache* obj, int key) {
    int i = mapFind(obj->nState, obj->nKey, key);
    if (i < 0) return -1;
    Node* node = obj->nVal[i];
    changeFreq(obj, node);
    return node->val;
}

void lFUCachePut(LFUCache* obj, int key, int value) {
    int i = mapFind(obj->nState, obj->nKey, key);
    if (i >= 0) {
        Node* node = obj->nVal[i];
        changeFreq(obj, node);
        node->val = value;
    } else if (obj->max) {
        if (obj->cache == obj->max) removeFirst(obj);
        obj->cache += 1;
        Node* newn = (Node*)malloc(sizeof(Node));
        newn->key = key; newn->val = value; newn->freq = 1;
        Node* fl1 = freqLastGet(obj, 1);
        newn->pre = fl1 ? fl1 : obj->head;
        newn->next = newn->pre->next;
        newn->pre->next = newn;
        newn->next->pre = newn;
        mapSet(obj->fState, obj->fKey, obj->fVal, 1, newn);
        mapSet(obj->nState, obj->nKey, obj->nVal, key, newn);
    }
}

void lFUCacheFree(LFUCache* obj) {
    Node* c = obj->head->next;
    while (c != obj->tail) {
        Node* nx = c->next;
        free(c);
        c = nx;
    }
    free(obj->head);
    free(obj->tail);
    free(obj);
}
