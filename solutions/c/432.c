// 432. All O`one Data Structure
#include "common.h"

// 节点：键、计数值、前后指针
typedef struct _AONode {
    char* key;
    int value;
    struct _AONode* pre;
    struct _AONode* next;
} AONode;

// 计数值 -> 首/尾节点 的映射项
typedef struct {
    int value;
    AONode* first;
    AONode* last;
    int used;
} ValEntry;

// 键 -> 节点 的映射项
typedef struct {
    char* key;
    AONode* node;
    int used;
} KeyEntry;

typedef struct {
    AONode* head;
    AONode* tail;
    ValEntry vals[8192];   // 线性表，按 value 查找
    KeyEntry keys[8192];   // 线性表，按 key 查找
} AllOne;

// 把节点插到 prev 之后
static void aoAdd(AONode* prev, AONode* node) {
    node->pre = prev;
    node->next = prev->next;
    node->pre->next = node;
    node->next->pre = node;
}

// 从双向链表移除节点
static void aoRemove(AONode* node) {
    node->pre->next = node->next;
    node->next->pre = node->pre;
}

static ValEntry* valEntry(AllOne* o, int v) {
    for (int i = 0; i < 8192; i++) {
        if (o->vals[i].used && o->vals[i].value == v) return &o->vals[i];
    }
    for (int i = 0; i < 8192; i++) {
        if (!o->vals[i].used) { o->vals[i].used = 1; o->vals[i].value = v; o->vals[i].first = NULL; o->vals[i].last = NULL; return &o->vals[i]; }
    }
    return NULL;
}

static ValEntry* valFind(AllOne* o, int v) {
    for (int i = 0; i < 8192; i++) {
        if (o->vals[i].used && o->vals[i].value == v) return &o->vals[i];
    }
    return NULL;
}

static void valDel(AllOne* o, int v) {
    ValEntry* e = valFind(o, v);
    if (e) e->used = 0;
}

static KeyEntry* keyFind(AllOne* o, const char* key) {
    for (int i = 0; i < 8192; i++) {
        if (o->keys[i].used && strcmp(o->keys[i].key, key) == 0) return &o->keys[i];
    }
    return NULL;
}

static void keySet(AllOne* o, const char* key, AONode* node) {
    KeyEntry* e = keyFind(o, key);
    if (e) { e->node = node; return; }
    for (int i = 0; i < 8192; i++) {
        if (!o->keys[i].used) {
            o->keys[i].used = 1;
            o->keys[i].key = strdup(key);
            o->keys[i].node = node;
            return;
        }
    }
}

static void keyDel(AllOne* o, const char* key) {
    KeyEntry* e = keyFind(o, key);
    if (e) { free(e->key); e->used = 0; e->node = NULL; }
}

AllOne* allOneCreate() {
    AllOne* o = (AllOne*)malloc(sizeof(AllOne));
    memset(o->vals, 0, sizeof(o->vals));
    memset(o->keys, 0, sizeof(o->keys));
    o->head = (AONode*)malloc(sizeof(AONode));
    o->tail = (AONode*)malloc(sizeof(AONode));
    o->head->key = NULL; o->head->value = -1;
    o->tail->key = NULL; o->tail->value = -1;
    o->head->next = o->tail;
    o->tail->pre = o->head;
    return o;
}

// 移除节点前，维护 first/last 映射
static void process(AllOne* o, AONode* node) {
    int v = node->value;
    ValEntry* e = valFind(o, v);
    if (!e) return;
    if (e->last == node && node->pre->value != v) {
        valDel(o, v);
    } else if (e->first == node) {
        e->first = node->next;
    } else if (e->last == node) {
        e->last = node->pre;
    }
}

// 重新插入并更新映射，d 为 +1 或 -1
static void process2(AllOne* o, AONode* node, AONode* prev, const char* key, int d) {
    if (keyFind(o, key)) {
        ValEntry* e = valFind(o, node->value + d);
        ValEntry* e2 = valFind(o, node->value);
        if (e && e->last) {
            aoAdd(e->last, node);
        } else if (e2 && e2->last) {
            aoAdd(e2->last, node);
        } else {
            aoAdd(prev, node);
        }
    } else {
        ValEntry* e1 = valFind(o, 1);
        node = (AONode*)malloc(sizeof(AONode));
        node->key = strdup(key);
        node->value = 0;
        if (e1 && e1->last) {
            aoAdd(e1->last, node);
        } else {
            aoAdd(o->head, node);
        }
    }
    node->value += d;
    ValEntry* en = valEntry(o, node->value);
    en->last = node;
    if (!en->first) en->first = node;
    if (!keyFind(o, key)) keySet(o, key, node);
}

void allOneInc(AllOne* o, const char* key) {
    KeyEntry* ke = keyFind(o, key);
    if (ke) {
        AONode* node = ke->node;
        AONode* prev = node->pre;
        process(o, node);
        aoRemove(node);
        process2(o, node, prev, key, 1);
    } else {
        process2(o, NULL, NULL, key, 1);
    }
}

void allOneDec(AllOne* o, const char* key) {
    KeyEntry* ke = keyFind(o, key);
    if (ke) {
        AONode* node = ke->node;
        AONode* prev = node->pre;
        process(o, node);
        aoRemove(node);
        if (node->value != 1) {
            process2(o, node, prev, key, -1);
        } else {
            keyDel(o, key);
        }
    }
}

char* allOneGetMaxKey(AllOne* o) {
    return o->tail->pre != o->head ? o->tail->pre->key : (char*)"";
}

char* allOneGetMinKey(AllOne* o) {
    return o->head->next != o->tail ? o->head->next->key : (char*)"";
}

void allOneFree(AllOne* o) {
    AONode* c = o->head->next;
    while (c != o->tail) {
        AONode* nx = c->next;
        if (c->key) free(c->key);
        free(c);
        c = nx;
    }
    for (int i = 0; i < 8192; i++) if (o->keys[i].used) free(o->keys[i].key);
    free(o->head);
    free(o->tail);
    free(o);
}
