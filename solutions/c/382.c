// 382. Linked List Random Node
#include "common.h"
#include <stdlib.h>

// 初始化时把链表值转存到数组 arr，getRandom 直接随机取一个
typedef struct {
    int* arr;
    int size;
} Solution;

Solution* solutionCreate(struct ListNode* head) {
    Solution* obj = (Solution*)malloc(sizeof(Solution));
    int n = 0;
    for (struct ListNode* c = head; c; c = c->next) n++;
    obj->arr = (int*)malloc(sizeof(int) * (n > 0 ? n : 1));
    int i = 0;
    for (struct ListNode* c = head; c; c = c->next) obj->arr[i++] = c->val;
    obj->size = n;
    return obj;
}

int solutionGetRandom(Solution* obj) {
    return obj->arr[rand() % obj->size];
}

void solutionFree(Solution* obj) {
    free(obj->arr);
    free(obj);
}
