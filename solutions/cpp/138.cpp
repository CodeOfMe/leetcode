// 138. Copy List with Random Pointer
#include "common.h"

// 本题节点带 random 指针，自行给出最小定义
struct Node {
    int val;
    Node* next;
    Node* random;
    Node(int x) : val(x), next(nullptr), random(nullptr) {}
};

class Solution {
public:
    // 复制随机链表：用字典存储新旧节点映射，便于快速查找
    Node* copyRandomList(Node* head) {
        // 使用字典存储新旧节点的映射关系，懒创建新节点
        unordered_map<Node*, Node*> dic;
        dic[nullptr] = nullptr;  // 处理空指针情况

        // 遍历原链表构建新的链表结构
        Node* n = head;
        while (n) {
            // 懒创建：若 n 对应的新节点不存在则新建一个空节点
            if (dic.find(n) == dic.end()) dic[n] = new Node(0);
            // 设置新节点的值、next 和 random 属性
            dic[n]->val = n->val;
            if (dic.find(n->next) == dic.end()) dic[n->next] = n->next ? new Node(0) : nullptr;
            dic[n]->next = dic[n->next];
            if (dic.find(n->random) == dic.end()) dic[n->random] = n->random ? new Node(0) : nullptr;
            dic[n]->random = dic[n->random];
            n = n->next;
        }
        return dic[head];  // 返回复制后的链表头节点
    }
};
