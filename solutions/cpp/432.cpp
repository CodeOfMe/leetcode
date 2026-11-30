// 432. All O`one Data Structure
#include "common.h"

// 节点类：包含键、值，以及前后指针
struct Node {
    string key, val;
    int value;       // 计数值（Python 里 value 即整数计数）
    Node* next;
    Node* pre;
    Node(const string& k, int v) : key(k), value(v), next(nullptr), pre(nullptr) {}
};

class AllOne {
    // 头尾哨兵 + 双向循环链表，键到节点的映射，以及每个计数值的首/尾节点映射
    unordered_map<int, Node*> first;  // 小于等于当前值的第一个节点
    unordered_map<int, Node*> last;   // 大于等于当前值的最后一个节点
    unordered_map<string, Node*> keys; // 键到节点的映射
    Node* head;                        // 头哨兵
    Node* tail;                        // 尾哨兵

    // 将节点插到 prev 之后
    void add(Node* prev, Node* node) {
        node->pre = prev;
        node->next = prev->next;
        node->pre->next = node;
        node->next->pre = node;
    }

    // 从双向链表移除节点
    void remove(Node* node) {
        node->pre->next = node->next;
        node->next->pre = node->pre;
    }

    // 移除节点前，维护 first/last 映射
    void process(Node* node) {
        int v = node->value;
        if (last[v] == node && node->pre->value != v) {
            first.erase(v);
            last.erase(v);
        } else if (first[v] == node) {
            first[v] = node->next;
        } else if (last[v] == node) {
            last[v] = node->pre;
        }
    }

    // 把节点重新插入并更新映射，d 为 +1 或 -1
    void process2(Node* node, Node* prev, const string& key, int d) {
        if (keys.count(key)) {
            if (last.count(node->value + d)) {
                add(last[node->value + d], node);
            } else if (last.count(node->value)) {
                add(last[node->value], node);
            } else {
                add(prev, node);
            }
        } else if (last.count(1)) {
            node = new Node(key, 0);
            add(last[1], node);
        } else {
            node = new Node(key, 0);
            add(head, node);
        }
        node->value += d;
        last[node->value] = node;
        if (!first.count(node->value)) first[node->value] = node;
        if (!keys.count(key)) keys[key] = node;
    }

public:
    AllOne() {
        head = new Node("", -1);
        tail = new Node("", -1);
        head->next = tail;
        tail->pre = head;
    }

    void inc(string key) {
        if (keys.count(key)) {
            Node* node = keys[key];
            Node* prev = node->pre;
            process(node);
            remove(node);
            process2(node, prev, key, 1);
        } else {
            process2(nullptr, nullptr, key, 1);
        }
    }

    void dec(string key) {
        if (keys.count(key)) {
            Node* node = keys[key];
            Node* prev = node->pre;
            process(node);
            remove(node);
            if (node->value != 1) {
                process2(node, prev, key, -1);
            } else {
                keys.erase(key);
            }
        }
    }

    string getMaxKey() {
        return tail->pre != head ? tail->pre->key : "";
    }

    string getMinKey() {
        return head->next != tail ? head->next->key : "";
    }
};
