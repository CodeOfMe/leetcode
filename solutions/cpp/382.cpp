// 382. Linked List Random Node
#include "common.h"
struct ListNode { int val; ListNode* next; ListNode():val(0),next(nullptr){} };
class Solution {
    // 初始化时将链表转换为列表 arr
    vector<int> arr;
public:
    Solution(ListNode* head) {
        ListNode* cur = head;  // 遍历链表
        while (cur) {
            arr.push_back(cur->val);
            cur = cur->next;
        }
    }

    int getRandom() {  // 随机返回 arr 中的一个元素
        return arr[rand() % arr.size()];
    }
};
