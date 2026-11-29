// 752. Open the Lock
impl Solution {
    fn atoi4(s: &str) -> usize {
        let mut v = 0usize;
        for b in s.bytes() { v = v * 10 + (b - b'0') as usize; }
        v
    }

    pub fn open_lock(deadends: Vec<String>, target: String) -> i32 {
        // 广度优先搜索所有转盘状态。moved 是已访问/禁用集合，逐层扩展直到命中 target。
        // 状态是 4 位数字串，用整数 0..9999 编码，配 visited 数组。
        let mut moved = vec![false; 10000];
        for d in &deadends { moved[Self::atoi4(d)] = true; }
        if moved[0] { return -1; } // 起始状态 "0000" 在禁用列表中直接失败
        let tgt = Self::atoi4(&target);
        if tgt == 0 { return 0; }

        // 每一位 +1/-1 的转盘移动表
        let mv: [[usize; 2]; 10] =
            std::array::from_fn(|i| [(i + 1) % 10, (i + 9) % 10]);

        let mut q: Vec<usize> = vec![0];
        moved[0] = true;
        let mut cnt = 0i32;
        while !q.is_empty() {
            cnt += 1;
            let mut newq: Vec<usize> = Vec::new();
            for s in q {
                let mut d = [s / 1000, (s / 100) % 10, (s / 10) % 10, s % 10];
                for i in 0..4 {
                    let orig = d[i];
                    for k in 0..2 {
                        d[i] = mv[orig][k];
                        let cur = d[0] * 1000 + d[1] * 100 + d[2] * 10 + d[3];
                        if !moved[cur] {
                            if cur == tgt { return cnt; }
                            moved[cur] = true;
                            newq.push(cur);
                        }
                    }
                    d[i] = orig;
                }
            }
            q = newq; // 更新队列为当前新的转盘状态列表
        }
        -1
    }
}
