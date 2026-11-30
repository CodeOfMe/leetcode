// 460. LFU Cache
#include "common.h"

// 双向链表节点：键、值、频次，以及前驱/后继指针
struct Node {
    int key, val, freq;
    Node* next;
    Node* pre;
    Node(int k, int v, int f) : key(k), val(v), freq(f), next(nullptr), pre(nullptr) {}
};

class LFUCache {
public:
    int max;                              // 最大容量
    int cache;                            // 当前缓存数量
    unordered_map<int, Node*> Nodes;      // key -> 节点
    unordered_map<int, Node*> freqLast;   // freq -> 该频次链表的尾部节点
    Node* head;                           // 头哨兵
    Node* tail;                           // 尾哨兵

    LFUCache(int capacity) {
        max = capacity; cache = 0;
        head = new Node(0, 0, 0);
        tail = new Node(0, 0, 0);
        head->next = tail;
        tail->pre = head;
    }

    // 更新节点频次并调整双向链表结构
    void changeFreq(Node* node) {
        int f = node->freq;
        if (freqLast[f] == node) {
            if (node->pre->freq == f) {
                freqLast[f] = node->pre;
            } else {
                freqLast.erase(f);
            }
        }
        if (freqLast.count(f + 1)) {
            node->pre->next = node->next;
            node->next->pre = node->pre;
            node->pre = freqLast[f + 1];
            node->next = node->pre->next;
        } else if (freqLast.count(f)) {
            node->pre->next = node->next;
            node->next->pre = node->pre;
            node->pre = freqLast[f];
            node->next = node->pre->next;
        }
        node->pre->next = node;
        node->next->pre = node;
        freqLast[f + 1] = node;
        node->freq += 1;
    }

    // 移除并淘汰最不常用的节点(头节点后继)
    void removeFirst() {
        Node* node = head->next;
        int f = node->freq;
        node->pre->next = node->next;
        node->next->pre = node->pre;
        Nodes.erase(node->key);
        if (freqLast[f] == node) {
            freqLast.erase(f);
        }
        cache -= 1;
        delete node;
    }

    int get(int key) {
        auto it = Nodes.find(key);
        if (it != Nodes.end()) {
            changeFreq(it->second);
            return it->second->val;
        }
        return -1;
    }

    void put(int key, int value) {
        auto it = Nodes.find(key);
        if (it != Nodes.end()) {
            changeFreq(it->second);
            it->second->val = value;
        } else if (max) {
            if (cache == max) removeFirst();
            cache += 1;
            Node* newn = new Node(key, value, 1);
            newn->pre = freqLast.count(1) ? freqLast[1] : head;
            newn->next = newn->pre->next;
            newn->pre->next = newn;
            newn->next->pre = newn;
            freqLast[1] = newn;
            Nodes[key] = newn;
        }
    }
};
