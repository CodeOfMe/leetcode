// 1028. Recover a Tree From Preorder Traversal
impl Solution {
    // 解析前序字符串：每个节点前导 '-' 的个数即其深度。用 stack[d] 记录深度 d 的节点索引，
    // 新节点挂到 stack[d-1] 的 left（空）或 right（非空）。前序中子节点索引大于父节点，
    // 故按索引逆序组装 Box 树，保证子树先于父树构建。
    pub fn recover_from_preorder(s: String) -> Option<Box<TreeNode>> {
        let bytes = s.as_bytes();
        let n = bytes.len();

        let mut vals: Vec<i32> = Vec::new();
        let mut left: Vec<Option<usize>> = Vec::new();
        let mut right: Vec<Option<usize>> = Vec::new();
        let mut stack: Vec<usize> = vec![]; // 各深度当前节点索引，stack[d] 即深度 d

        let mut i = 0usize;
        while i < n {
            let mut depth = 0usize;
            while i < n && bytes[i] == b'-' { depth += 1; i += 1; }
            let mut val = 0i32;
            while i < n && bytes[i].is_ascii_digit() {
                val = val * 10 + (bytes[i] - b'0') as i32;
                i += 1;
            }

            let idx = vals.len();
            vals.push(val);
            left.push(None);
            right.push(None);

            if depth == 0 {
                // 根节点
            } else {
                let parent = stack[depth - 1];
                if left[parent].is_none() {
                    left[parent] = Some(idx);
                } else {
                    right[parent] = Some(idx);
                }
            }
            if stack.len() <= depth {
                stack.resize(depth + 1, 0);
            }
            stack[depth] = idx;
        }

        // 逆序组装：子节点索引大于父节点，先建子树
        let m = vals.len();
        let mut boxes: Vec<Option<Box<TreeNode>>> = (0..m).map(|_| None).collect();
        for idx in (0..m).rev() {
            let node = TreeNode {
                val: vals[idx],
                left: left[idx].and_then(|c| boxes[c].take()),
                right: right[idx].and_then(|c| boxes[c].take()),
            };
            boxes[idx] = Some(Box::new(node));
        }
        boxes.into_iter().next().unwrap_or(None)
    }
}
