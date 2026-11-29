// 708. Insert into a Sorted Circular Linked List
#include "common.h"

struct Node { int val; struct Node* next; };

struct Node* insert(struct Node* head, int insertVal) {
    // 空链表：构造自环单节点
    if (!head) {
        struct Node* node = (struct Node*)malloc(sizeof(struct Node));
        node->val = insertVal; node->next = node;
        return node;
    }
    struct Node* root = head;
    struct Node mn; mn.val = INT_MAX; mn.next = NULL;
    struct Node mx; mx.val = INT_MIN; mx.next = NULL;
    struct Node* mnP = &mn;
    struct Node* mxP = &mx;
    while (1) {
        if (head->val > mxP->val) mxP = head;
        if (head->val < mnP->val) mnP = head;
        // 落在正常升序区间，或处于尾到头的断点
        if ((head->val <= insertVal && insertVal <= head->next->val) ||
            (insertVal >= head->val && head->val > head->next->val)) {
            struct Node* node = (struct Node*)malloc(sizeof(struct Node));
            node->val = insertVal; node->next = head->next;
            head->next = node;
            return root;
        }
        head = head->next;
        if (head == root) break;
    }
    struct Node* node = (struct Node*)malloc(sizeof(struct Node));
    node->val = insertVal;
    if (insertVal > mxP->val) {
        node->next = mxP->next;
        mxP->next = node;
    } else {
        node->next = mnP->next;
        mnP->next = node;
        int t = mnP->val; mnP->val = node->val; node->val = t;
    }
    return root;
}
