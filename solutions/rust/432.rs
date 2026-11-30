// 432. O(1) 时间插入、删除和获取随机元素 / All O`one Data Structure
// 用连续编号（arena）模拟双向链表，避免 Rc/RefCell 的所有权纠缠，算法与 Python 一致。
use std::collections::HashMap;

// 哨兵/空指针的编号约定
const NIL: usize = usize::MAX;

struct AONode {
    key: String,
    value: i32,
    pre: usize,
    next: usize,
}

pub struct AllOne {
    nodes: Vec<AONode>,
    first: HashMap<i32, usize>, // 计数值 -> 第一个节点
    last: HashMap<i32, usize>,  // 计数值 -> 最后一个节点
    keys: HashMap<String, usize>, // 键 -> 节点
    head: usize,
    tail: usize,
}

impl AllOne {
    pub fn new() -> Self {
        let mut nodes = Vec::new();
        nodes.push(AONode { key: String::new(), value: -1, pre: NIL, next: NIL });
        let head = 0;
        nodes.push(AONode { key: String::new(), value: -1, pre: NIL, next: NIL });
        let tail = 1;
        nodes[head].next = tail;
        nodes[tail].pre = head;
        AllOne { nodes, first: HashMap::new(), last: HashMap::new(), keys: HashMap::new(), head, tail }
    }

    // 将 node 插到 prev 之后
    fn add(&mut self, prev: usize, node: usize) {
        let nxt = self.nodes[prev].next;
        self.nodes[node].pre = prev;
        self.nodes[node].next = nxt;
        self.nodes[prev].next = node;
        self.nodes[nxt].pre = node;
    }

    // 从链表移除 node
    fn remove(&mut self, node: usize) {
        let (pre, nxt) = (self.nodes[node].pre, self.nodes[node].next);
        self.nodes[pre].next = nxt;
        self.nodes[nxt].pre = pre;
    }

    // 移除前维护 first/last 映射
    fn process(&mut self, node: usize) {
        let v = self.nodes[node].value;
        let pre = self.nodes[node].pre;
        if self.last.get(&v) == Some(&node) && self.nodes[pre].value != v {
            self.first.remove(&v);
            self.last.remove(&v);
        } else if self.first.get(&v) == Some(&node) {
            let nxt = self.nodes[node].next;
            self.first.insert(v, nxt);
        } else if self.last.get(&v) == Some(&node) {
            let pre = self.nodes[node].pre;
            self.last.insert(v, pre);
        }
    }

    // 重新插入并更新映射，d 为 +1 或 -1
    fn process2(&mut self, node: usize, prev: usize, key: String, d: i32) {
        let mut node = node;
        if self.keys.contains_key(&key) {
            let nv = self.nodes[node].value + d;
            if let Some(&n) = self.last.get(&nv) {
                self.add(n, node);
            } else if let Some(&n) = self.last.get(&self.nodes[node].value) {
                self.add(n, node);
            } else {
                self.add(prev, node);
            }
        } else if let Some(&n) = self.last.get(&1) {
            self.nodes.push(AONode { key: key.clone(), value: 0, pre: NIL, next: NIL });
            node = self.nodes.len() - 1;
            self.add(n, node);
        } else {
            self.nodes.push(AONode { key: key.clone(), value: 0, pre: NIL, next: NIL });
            node = self.nodes.len() - 1;
            self.add(self.head, node);
        }
        self.nodes[node].value += d;
        let v = self.nodes[node].value;
        self.last.insert(v, node);
        self.first.entry(v).or_insert(node);
        self.keys.entry(key).or_insert(node);
    }

    pub fn inc(&mut self, key: String) {
        if let Some(&node) = self.keys.get(&key) {
            let prev = self.nodes[node].pre;
            self.process(node);
            self.remove(node);
            self.process2(node, prev, key, 1);
        } else {
            self.process2(NIL, NIL, key, 1);
        }
    }

    pub fn dec(&mut self, key: String) {
        if let Some(&node) = self.keys.get(&key) {
            let prev = self.nodes[node].pre;
            self.process(node);
            self.remove(node);
            if self.nodes[node].value != 1 {
                self.process2(node, prev, key, -1);
            } else {
                self.keys.remove(&key);
            }
        }
    }

    pub fn get_max_key(&self) -> String {
        let pre = self.nodes[self.tail].pre;
        if pre != self.head { self.nodes[pre].key.clone() } else { String::new() }
    }

    pub fn get_min_key(&self) -> String {
        let nxt = self.nodes[self.head].next;
        if nxt != self.tail { self.nodes[nxt].key.clone() } else { String::new() }
    }
}
