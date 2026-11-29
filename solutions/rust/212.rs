// 212. Word Search II
// 数组式字典树：节点 0 为根，ch[26] 为子节点编号，term 记录以该节点结尾的单词下标。
use std::collections::HashSet;

struct Node212 {
    ch: [i32; 26],
    term: i32,
}

impl Node212 {
    fn new() -> Self {
        Node212 { ch: [-1; 26], term: -1 }
    }
}

impl Solution {
    pub fn find_words(board: Vec<Vec<char>>, words: Vec<String>) -> Vec<String> {
        let m = board.len();
        let n = if m > 0 { board[0].len() } else { 0 };
        let mut trie: Vec<Node212> = vec![Node212::new()];
        for (wi, w) in words.iter().enumerate() {
            let mut cur = 0usize;
            for c in w.chars() {
                let idx = (c as u8 - b'a') as usize;
                if trie[cur].ch[idx] == -1 {
                    trie.push(Node212::new());
                    trie[cur].ch[idx] = (trie.len() - 1) as i32;
                }
                cur = trie[cur].ch[idx] as usize;
            }
            trie[cur].term = wi as i32;
        }
        let mut visited = vec![vec![false; n]; m];
        let mut res: Vec<String> = Vec::new();
        let mut res_set: HashSet<String> = HashSet::new();

        // 用闭包无法递归，改用显式栈式 DFS 的辅助结构。
        // 这里用内部函数 + 通过参数传递所有可变状态。
        fn explore(
            i: usize, j: usize, cur: usize,
            board: &Vec<Vec<char>>, trie: &Vec<Node212>, visited: &mut Vec<Vec<bool>>,
            words: &Vec<String>, res: &mut Vec<String>, res_set: &mut HashSet<String>,
            m: usize, n: usize,
        ) {
            visited[i][j] = true;
            let t = trie[cur].term;
            if t >= 0 {
                let w = words[t as usize].clone();
                if !res_set.contains(&w) {
                    res.push(w.clone());
                    res_set.insert(w);
                }
            }
            let dx: [isize; 4] = [-1, 1, 0, 0];
            let dy: [isize; 4] = [0, 0, -1, 1];
            for d in 0..4 {
                let x = i as isize + dx[d];
                let y = j as isize + dy[d];
                if x >= 0 && x < m as isize && y >= 0 && y < n as isize {
                    let (x, y) = (x as usize, y as usize);
                    if !visited[x][y] {
                        let c = board[x][y] as u8;
                        if c >= b'a' && c <= b'z' {
                            let idx = (c - b'a') as usize;
                            if trie[cur].ch[idx] != -1 {
                                explore(x, y, trie[cur].ch[idx] as usize,
                                    board, trie, visited, words, res, res_set, m, n);
                            }
                        }
                    }
                }
            }
            visited[i][j] = false;
        }

        for i in 0..m {
            for j in 0..n {
                let c = board[i][j] as u8;
                if c >= b'a' && c <= b'z' {
                    let idx = (c - b'a') as usize;
                    if trie[0].ch[idx] != -1 {
                        explore(i, j, trie[0].ch[idx] as usize,
                            &board, &trie, &mut visited, &words, &mut res, &mut res_set, m, n);
                    }
                }
            }
        }
        res
    }
}
