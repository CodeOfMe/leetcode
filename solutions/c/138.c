// 138. Copy List with Random Pointer
#include "common.h"

// 本题节点带 random 指针，common.h 未定义，自行给出最小定义
struct Node { int val; struct Node *next; struct Node *random; };

// 用开放寻址哈希表记录 原节点 -> 新节点 的映射，忠实移植 Python 的字典懒创建
#define CAP 8192
static struct Node* mapKey[CAP];
static struct Node* mapVal[CAP];

static int findSlot(struct Node* key) {
    unsigned long long addr = (unsigned long long)(size_t)key;
    int p = (int)(addr % CAP);
    while (mapKey[p] && mapKey[p] != key) p = (p + 1) % CAP;
    return p;
}

// 懒创建：若 key 对应的新节点不存在则新建一个空节点
static struct Node* get(struct Node* key) {
    if (!key) return NULL;
    int p = findSlot(key);
    if (!mapKey[p]) {
        mapKey[p] = key;
        mapVal[p] = (struct Node*)malloc(sizeof(struct Node));
        mapVal[p]->val = 0; mapVal[p]->next = NULL; mapVal[p]->random = NULL;
    }
    return mapVal[p];
}

struct Node* copyRandomList(struct Node* head) {
    for (int i = 0; i < CAP; i++) { mapKey[i] = NULL; mapVal[i] = NULL; }

    // 遍历原链表构建新链表结构
    struct Node* n = head;
    while (n) {
        struct Node* nn = get(n);
        nn->val = n->val;
        nn->next = get(n->next);
        nn->random = get(n->random);
        n = n->next;
    }
    return get(head);   // 返回复制后的链表头节点
}
