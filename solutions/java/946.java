// 946. Validate Stack Sequences
import java.util.*;
class Solution {
    // 用辅助数组 arr 模拟栈，i 跟踪 popped 当前待匹配元素。
    // 每次压入后，若栈顶等于 popped[i] 就出栈并 i++。
    // 最后检查 arr 剩余元素能否逆序匹配 popped 的剩余部分。
    public boolean validateStackSequences(int[] pushed, int[] popped) {
        Deque<Integer> arr = new ArrayDeque<>();
        int i = 0;
        for (int num : pushed) {
            arr.push(num);
            while (!arr.isEmpty() && arr.peek() == popped[i]) { i++; arr.pop(); }
        }
        // 检查 arr 剩余元素是否逆序匹配 popped[i:]：
        // Deque 里队首是栈顶（对应 Python arr 的末尾），故第 j 个（从栈顶数）
        // 应等于 popped[i + j]，与 Python arr == popped[i:][::-1] 等价。
        int top = arr.size();
        if (popped.length - i != top) return false;
        int j = 0;
        for (int v : arr) {
            if (v != popped[i + j]) return false;
            j++;
        }
        return true;
    }
}
