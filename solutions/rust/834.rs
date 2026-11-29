// 834. Sum of Distances in Tree
fn dfs1(root: usize, pre: i32, tree: &Vec<Vec<usize>>, res: &mut Vec<i32>, cnt: &mut Vec<i32>) {
    for &ni in &tree[root] {
        let i = ni as i32;
        if i != pre {
            dfs1(ni, root as i32, tree, res, cnt);
            cnt[root] += cnt[ni]; // 累计子树节点数
            res[root] += res[ni] + cnt[ni];
        }
    }
}

fn dfs2(root: usize, pre: i32, tree: &Vec<Vec<usize>>, res: &mut Vec<i32>, cnt: &Vec<i32>, n: i32) {
    for &ni in &tree[root] {
        let i = ni as i32;
        if i != pre {
            res[ni] = res[root] - cnt[ni] + n - cnt[ni];
            dfs2(ni, root as i32, tree, res, cnt, n);
        }
    }
}

impl Solution {
    pub fn sum_of_distances_in_tree(n: i32, edges: Vec<Vec<i32>>) -> Vec<i32> {
        let nn = n as usize;
        let mut tree = vec![Vec::new(); nn];
        for e in &edges {
            let (a, b) = (e[0] as usize, e[1] as usize);
            tree[a].push(b);
            tree[b].push(a);
        }
        let mut res = vec![0i32; nn];
        let mut cnt = vec![1i32; nn];
        if nn > 0 {
            dfs1(0, -1, &tree, &mut res, &mut cnt);
            dfs2(0, -1, &tree, &mut res, &cnt, n);
        }
        res
    }
}
