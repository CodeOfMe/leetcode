// 460. LFU Cache
import java.util.*;

class LFUNode {  // 双向链表节点：键、值、频次与前驱/后继指针
    int key, val, freq;
    LFUNode next, pre;
    LFUNode(int k, int v, int f) {
        this.key = k; this.val = v; this.freq = f;
    }
}

class LFUCache {
    int max;                              // 最大容量
    int cache;                            // 当前缓存数量
    Map<Integer, LFUNode> Nodes;          // key -> 节点
    Map<Integer, LFUNode> freqLast;       // freq -> 该频次链表尾部节点
    LFUNode head, tail;                   // 头尾哨兵

    public LFUCache(int capacity) {
        max = capacity; cache = 0;
        Nodes = new HashMap<>();
        freqLast = new HashMap<>();
        head = new LFUNode(0, 0, 0);
        tail = new LFUNode(0, 0, 0);
        head.next = tail;
        tail.pre = head;
    }

    // 更新节点频次并调整双向链表结构
    private void changeFreq(LFUNode node) {
        int f = node.freq;
        if (freqLast.get(f) == node) {
            if (node.pre.freq == f) {
                freqLast.put(f, node.pre);
            } else {
                freqLast.remove(f);
            }
        }
        if (freqLast.containsKey(f + 1)) {
            node.pre.next = node.next;
            node.next.pre = node.pre;
            node.pre = freqLast.get(f + 1);
            node.next = node.pre.next;
        } else if (freqLast.containsKey(f)) {
            node.pre.next = node.next;
            node.next.pre = node.pre;
            node.pre = freqLast.get(f);
            node.next = node.pre.next;
        }
        node.pre.next = node;
        node.next.pre = node;
        freqLast.put(f + 1, node);
        node.freq += 1;
    }

    // 移除并淘汰最不常用的节点(头节点后继)
    private void removeFirst() {
        LFUNode node = head.next;
        int f = node.freq;
        node.pre.next = node.next;
        node.next.pre = node.pre;
        Nodes.remove(node.key);
        if (freqLast.get(f) == node) {
            freqLast.remove(f);
        }
        cache -= 1;
    }

    public int get(int key) {
        if (Nodes.containsKey(key)) {
            LFUNode node = Nodes.get(key);
            changeFreq(node);
            return node.val;
        }
        return -1;
    }

    public void put(int key, int value) {
        if (Nodes.containsKey(key)) {
            LFUNode node = Nodes.get(key);
            changeFreq(node);
            node.val = value;
        } else if (max != 0) {
            if (cache == max) removeFirst();
            cache += 1;
            LFUNode newn = new LFUNode(key, value, 1);
            newn.pre = freqLast.containsKey(1) ? freqLast.get(1) : head;
            newn.next = newn.pre.next;
            newn.pre.next = newn;
            newn.next.pre = newn;
            freqLast.put(1, newn);
            Nodes.put(key, newn);
        }
    }
}
