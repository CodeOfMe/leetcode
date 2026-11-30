// 946. Validate Stack Sequences
impl Solution {
    // 用辅助数组 arr 模拟栈，i 跟踪 popped 当前待匹配元素。
    // 每次压入后，若栈顶等于 popped[i] 就出栈并 i++。
    // 最后检查 arr 剩余元素能否逆序匹配 popped 的剩余部分。
    pub fn validate_stack_sequences(pushed: Vec<i32>, popped: Vec<i32>) -> bool {
        let mut arr: Vec<i32> = Vec::new();
        let mut i = 0usize;
        for &num in &pushed {
            arr.push(num);
            while !arr.is_empty() && arr[arr.len() - 1] == popped[i] {
                i += 1;
                arr.pop();
            }
        }
        // 检查 arr 剩余元素是否逆序匹配 popped[i:]
        let rem = &popped[i..];
        if arr.len() != rem.len() {
            return false;
        }
        for k in 0..arr.len() {
            if arr[k] != rem[rem.len() - 1 - k] {
                return false;
            }
        }
        true
    }
}
