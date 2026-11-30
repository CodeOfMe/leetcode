// 460. LFU Cache
use std::collections::HashMap;

// 双向链表节点：键、值、频次，以及前驱/后继在 arena 中的下标
#[derive(Clone)]
struct LfuNode {
    key: i32,
    val: i32,
    freq: i32,
    next: usize,
    pre: usize,
}

// 用 arena(下标模拟指针) 的双向链表 + 两张哈希表实现 O(1) LFU
pub struct LFUCache {
    max: i32,                          // 最大容量
    cache: i32,                        // 当前缓存数量
    nodes: HashMap<i32, usize>,        // key -> 节点下标
    freq_last: HashMap<i32, usize>,    // freq -> 该频次链表尾部下标
    arena: Vec<LfuNode>,               // 节点池, 下标 0=head 哨兵, 1=tail 哨兵
}

impl LFUCache {
    pub fn new(capacity: i32) -> Self {
        let mut arena = Vec::new();
        // 头尾哨兵
        arena.push(LfuNode { key: 0, val: 0, freq: 0, next: 1, pre: usize::MAX });
        arena.push(LfuNode { key: 0, val: 0, freq: 0, next: usize::MAX, pre: 0 });
        LFUCache {
            max: capacity,
            cache: 0,
            nodes: HashMap::new(),
            freq_last: HashMap::new(),
            arena,
        }
    }

    // 更新节点频次并调整双向链表结构
    fn change_freq(&mut self, ni: usize) {
        let f = self.arena[ni].freq;
        // 若当前节点是频次 f 链表的尾部，则移动或删除该尾部记录
        if self.freq_last.get(&f) == Some(&ni) {
            let pre = self.arena[ni].pre;
            if self.arena[pre].freq == f {
                self.freq_last.insert(f, pre);
            } else {
                self.freq_last.remove(&f);
            }
        }
        if let Some(&anchor) = self.freq_last.get(&(f + 1)) {
            // 摘出并插到频次 f+1 的尾部之后
            let pre = self.arena[ni].pre;
            let next = self.arena[ni].next;
            self.arena[pre].next = next;
            self.arena[next].pre = pre;
            self.arena[ni].pre = anchor;
            self.arena[ni].next = self.arena[anchor].next;
        } else if let Some(&anchor) = self.freq_last.get(&f) {
            let pre = self.arena[ni].pre;
            let next = self.arena[ni].next;
            self.arena[pre].next = next;
            self.arena[next].pre = pre;
            self.arena[ni].pre = anchor;
            self.arena[ni].next = self.arena[anchor].next;
        }
        // 把节点重新接回：节点.pre.next = 节点.next.pre = 节点
        let pre = self.arena[ni].pre;
        let next = self.arena[ni].next;
        self.arena[pre].next = ni;
        self.arena[next].pre = ni;
        self.freq_last.insert(f + 1, ni);
        self.arena[ni].freq += 1;
    }

    // 移除并淘汰最不常用的节点(头哨兵的后继)
    fn remove_first(&mut self) {
        let ni = self.arena[0].next;
        let f = self.arena[ni].freq;
        let pre = self.arena[ni].pre;
        let next = self.arena[ni].next;
        self.arena[pre].next = next;
        self.arena[next].pre = pre;
        let key = self.arena[ni].key;
        self.nodes.remove(&key);
        if self.freq_last.get(&f) == Some(&ni) {
            self.freq_last.remove(&f);
        }
        self.cache -= 1;
    }

    pub fn get(&mut self, key: i32) -> i32 {
        if let Some(&ni) = self.nodes.get(&key) {
            self.change_freq(ni);
            self.arena[ni].val
        } else {
            -1
        }
    }

    pub fn put(&mut self, key: i32, value: i32) {
        if let Some(&ni) = self.nodes.get(&key) {
            self.change_freq(ni);
            self.arena[ni].val = value;
        } else if self.max != 0 {
            if self.cache == self.max {
                self.remove_first();
            }
            self.cache += 1;
            // 新节点频次为 1, 插在频次 1 链尾之后, 若无则接在头哨兵之后
            let anchor = self.freq_last.get(&1).cloned().unwrap_or(0);
            let nxt = self.arena[anchor].next;
            let ni = self.arena.len();
            self.arena.push(LfuNode { key, val: value, freq: 1, next: nxt, pre: anchor });
            self.arena[anchor].next = ni;
            self.arena[nxt].pre = ni;
            self.freq_last.insert(1, ni);
            self.nodes.insert(key, ni);
        }
    }
}
