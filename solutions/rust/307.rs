// 307. Range Sum Query - Mutable
#[allow(dead_code)]
pub struct NumArray {
    // 与 Python 一致：数组下标表示的线段树，dfs 递归 build/update/query。
    tree: Vec<i64>,
    n: usize,
}

fn pow2ceil(x: usize) -> usize {
    let mut p = 1;
    while p < x {
        p <<= 1;
    }
    p
}

fn build(tree: &mut Vec<i64>, nums: &Vec<i32>, node: usize, s: usize, e: usize) {
    if s == e {
        tree[node] = nums[s] as i64;
        return;
    }
    let m = (s + e) / 2;
    build(tree, nums, 2 * node + 1, s, m);
    build(tree, nums, 2 * node + 2, m + 1, e);
    tree[node] = tree[2 * node + 1] + tree[2 * node + 2];
}

fn upd(tree: &mut Vec<i64>, node: usize, s: usize, e: usize, idx: usize, val: i32) {
    if s == e {
        tree[node] = val as i64;
        return;
    }
    let m = (s + e) / 2;
    if s <= idx && idx <= m {
        upd(tree, 2 * node + 1, s, m, idx, val);
    } else {
        upd(tree, 2 * node + 2, m + 1, e, idx, val);
    }
    tree[node] = tree[2 * node + 1] + tree[2 * node + 2];
}

fn qry(tree: &Vec<i64>, node: usize, s: usize, e: usize, l: usize, r: usize) -> i64 {
    if r < s || l > e {
        return 0;
    }
    if l <= s && e <= r {
        return tree[node];
    }
    let m = (s + e) / 2;
    qry(tree, 2 * node + 1, s, m, l, r) + qry(tree, 2 * node + 2, m + 1, e, l, r)
}

impl NumArray {
    pub fn new(nums: Vec<i32>) -> Self {
        let n = nums.len();
        let mut tree = Vec::new();
        if n > 0 {
            tree = vec![0i64; 2 * pow2ceil(n) - 1];
            build(&mut tree, &nums, 0, 0, n - 1);
        }
        NumArray { tree, n }
    }

    pub fn update(&mut self, i: i32, val: i32) {
        upd(&mut self.tree, 0, 0, self.n - 1, i as usize, val);
    }

    pub fn sum_range(&self, i: i32, j: i32) -> i32 {
        qry(&self.tree, 0, 0, self.n - 1, i as usize, j as usize) as i32
    }
}
