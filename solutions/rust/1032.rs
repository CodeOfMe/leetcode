// 1032. Stream of Characters

// 前向 Trie 节点：next 存子节点在节点池里的下标（0 表示不存在），
// end 标记单词结尾（对应 Python 里的 '#'）
struct Node {
    next: [usize; 26],
    end: bool,
}

fn new_node() -> Node {
    Node { next: [0; 26], end: false }
}

// waiting 保存当前正在匹配的节点下标（模拟 NFA）
struct StreamChecker {
    nodes: Vec<Node>,
    waiting: Vec<usize>,
}

impl StreamChecker {
    fn new(words: Vec<String>) -> Self {
        let mut nodes = vec![new_node()]; // 0 号是根
        for w in &words {
            // 构建 Trie 树并插入所有单词
            let mut cur = 0usize;
            for b in w.bytes() {
                let idx = (b - b'a') as usize;
                if nodes[cur].next[idx] == 0 {
                    nodes.push(new_node());
                    let nxt = nodes.len() - 1;
                    nodes[cur].next[idx] = nxt;
                }
                cur = nodes[cur].next[idx];
            }
            nodes[cur].end = true;
        }
        StreamChecker { nodes, waiting: Vec::new() }
    }

    fn query(&mut self, letter: char) -> bool {
        let idx = (letter as u8 - b'a') as usize;
        // waiting = [node[letter] for node in waiting + [trie] if letter in node]
        let mut cur = self.waiting.clone();
        cur.push(0);
        let mut nw: Vec<usize> = Vec::with_capacity(cur.len());
        for n in cur {
            let nx = self.nodes[n].next[idx];
            if nx != 0 {
                nw.push(nx);
            }
        }
        let hit = nw.iter().any(|&n| self.nodes[n].end); // any("#" in node)
        self.waiting = nw;
        hit
    }
}
