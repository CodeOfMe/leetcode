// 146. LRU Cache
#include "common.h"

// 双向链表节点
struct Node {
    int key, val;
    Node* next;
    Node* pre;
    Node(int k, int v) : key(k), val(v), next(nullptr), pre(nullptr) {}
};

class LRUCache {
public:
    unordered_map<int, Node*> dic;  // 存储键到节点的映射
    int n;                          // 缓存容量
    Node* head;                     // 头哨兵
    Node* tail;                     // 尾哨兵

    // 从链表移除指定节点并更新字典
    void remove(Node* node) {
        node->pre->next = node->next;
        node->next->pre = node->pre;
        dic.erase(node->key);
    }

    // 把节点添加到链表尾部并更新字典
    void add(Node* node) {
        node->pre = tail->pre;
        node->next = tail;
        tail->pre->next = node;
        tail->pre = node;
        dic[node->key] = node;
    }

    LRUCache(int capacity) {
        n = capacity;
        head = new Node(0, 0);
        tail = new Node(0, 0);
        head->next = tail;
        tail->pre = head;
    }

    // 获取键对应值，并把该元素移到链表末尾
    int get(int key) {
        auto it = dic.find(key);
        if (it != dic.end()) {
            Node* node = it->second;
            remove(node);
            add(node);
            return node->val;
        }
        return -1;
    }

    // 插入新元素，已存在则更新值并移到末尾，超容量淘汰最久未用
    void put(int key, int value) {
        auto it = dic.find(key);
        if (it != dic.end()) {
            remove(it->second);
        }
        Node* node = new Node(key, value);
        add(node);
        if ((int)dic.size() > n) {
            remove(head->next);
        }
    }
};
